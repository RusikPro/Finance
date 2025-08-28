#include <cstdint>
#include <map>
#include <list>
#include <unordered_map>
#include <vector>
#include <limits>
#include <utility>
#include <algorithm>

using Price   = std::int64_t;
using Qty     = std::int64_t;
using OrderId = std::uint64_t;

enum class Side : std::uint8_t { Bid, Ask };

struct Order
{
    OrderId id{};
    Qty qty{};
};

struct Level
{
    Price px{};
    Qty   agg{0};
    std::list< Order > fifo; // front = oldest
};

using BidsMap = std::map< Price, Level, std::greater< Price > >; // best bid = begin()
using AsksMap = std::map< Price, Level, std::less< Price > >;   // best ask = begin()

struct Handle
{
    Side side{};
    Price px{};
    std::list< Order >::iterator it;    // iterator into Level::fifo
    Level* lvl{};                   // back‑pointer (valid while level exists)
};

class OrderBook
{
    BidsMap m_bids{};
    AsksMap m_asks{};
    std::unordered_map<OrderId, Handle> m_index{}; // id -> handle
public:
    OrderBook() = default;

    // ------------------------- Per‑ORDER API -------------------------------
    void Add ( OrderId _id, Side _side, Price _price, Qty _qty )
    {
        if ( _qty <= 0 )
            return;

        // If id exists, treat as replace to avoid duplicates at different prices
        auto f = m_index.find( _id );
        if ( f != m_index.end() )
            Delete( _id );

        Level& lvl = level_for( _side, _price );
        lvl.agg += _qty;
        lvl.fifo.emplace_back( Order{ _id, _qty } );
        auto it = std::prev( lvl.fifo.end() );
        m_index[ _id ] = Handle{ _side, _price, it, &lvl };
    }

    // Absolute quantity at SAME price; <=0 acts like Delete
    void Modify ( OrderId id, Qty newQty )
    {
        auto f = m_index.find( id );
        if ( f == m_index.end() )
            return;

        if ( newQty <= 0 )
        {
            Delete( id );
            return;
        }
        Handle h = f->second; // copy; iterator remains valid
        const Qty old = h.it->qty;
        if ( newQty == old )
            return;
        const Qty delta = newQty - old;
        h.it->qty = newQty;
        h.lvl->agg += delta;
    }

    void Delete ( OrderId id )
    {
        auto f = m_index.find( id );
        if ( f == m_index.end() )
            return;
        Handle h = f->second;
        h.lvl->agg -= h.it->qty;
        h.lvl->fifo.erase(h.it);
        m_index.erase(f);
        maybe_erase_level(h.side, h.px, h.lvl);
    }

    // Convenience: price/side change => cancel+new (priority resets)
    void Replace(OrderId id, Side newSide, Price newPrice, Qty newQty) {
        Delete(id);
        if (newQty > 0) Add(id, newSide, newPrice, newQty);
    }

    // ------------------------- Aggregate helpers ---------------------------
    // Kept for compatibility; prefer per‑order API in this version.
    void upsert(Side side, Price price, Qty delta_qty) {
        if (delta_qty == 0) return;
        Level& lvl = level_for(side, price);
        lvl.agg += delta_qty;
        if (lvl.agg <= 0) erase_level(side, price);
    }

    void set_level(Side side, Price price, Qty new_qty) {
        if (new_qty <= 0) { erase_level(side, price); return; }
        Level& lvl = level_for(side, price);
        // WARNING: this overwrites aggregate without touching per‑order fifo
        lvl.agg = new_qty;
    }

    // ------------------------------ Queries --------------------------------
    std::pair<Price, Qty> best_bid() const {
        if (m_bids.empty()) return {std::numeric_limits<Price>::min(), 0};
        const auto& lvl = m_bids.begin()->second; return {lvl.px, lvl.agg};
    }
    std::pair<Price, Qty> best_ask() const {
        if (m_asks.empty()) return {std::numeric_limits<Price>::max(), 0};
        const auto& lvl = m_asks.begin()->second; return {lvl.px, lvl.agg};
    }

    Qty qty_at(Side s, Price p) const {
        if (s == Side::Bid) { auto it=m_bids.find(p); return (it==m_bids.end())?0:it->second.agg; }
        else                { auto it=m_asks.find(p); return (it==m_asks.end())?0:it->second.agg; }
    }

    std::vector<std::pair<Price, Qty>> top_levels(Side s, std::size_t n) const {
        std::vector<std::pair<Price, Qty>> out; out.reserve(n);
        if (s == Side::Bid) for (auto it=m_bids.begin(); it!=m_bids.end() && out.size()<n; ++it)
            out.emplace_back(it->first, it->second.agg);
        else                for (auto it=m_asks.begin(); it!=m_asks.end() && out.size()<n; ++it)
            out.emplace_back(it->first, it->second.agg);
        return out;
    }

    // ------------------------------ Matching --------------------------------

private:

    template <class PriceMap>
    void consume_market_side ( PriceMap& opp, Qty& qty )
    {
        while ( qty > 0 && !opp.empty() )
        {
            auto lit = opp.begin();           // best price level for this side
            Level& lvl = lit->second;

            while ( qty > 0 && !lvl.fifo.empty() )
            {
                auto it = lvl.fifo.begin();   // oldest order at this price
                const Qty traded = std::min( qty, it->qty );
                it->qty  -= traded;
                qty      -= traded;
                lvl.agg  -= traded;
                if ( it->qty == 0 )
                {
                    m_index.erase(it->id);
                    lvl.fifo.erase(it);
                }
            }
            if ( lvl.fifo.empty() )
                opp.erase( lit );
        }
    }

public:

    // Only for demonstration/testing purposes
    Qty match_market ( Side taker, Qty qty )
    {
        if ( qty <= 0 )
            return 0;
        if ( taker == Side::Bid )
        {
            // Buyer hits the best asks (lowest first)
            consume_market_side(m_asks, qty);
        }
        else
        {
            // Seller hits the best bids (highest first)
            consume_market_side(m_bids, qty);
        }
        return qty; // residual
    }

    // --------------------------- Snapshots (L1/L2/L3) ------------------------

public:
    struct L1Snap
    {
        Price bid_px;
        Qty bid_qty;
        Price ask_px;
        Qty ask_qty;
    };

    L1Snap snapshot_L1 () const
    {
        auto [ bp, bq ] = best_bid();
        auto [ ap, aq ] = best_ask();
        return { bp, bq, ap, aq };
    }

    // L2 (market-by-price): top N levels on one side (alias of top_levels)
    std::vector< std::pair< Price, Qty > >
    snapshot_L2 ( Side s, std::size_t n ) const
    {
        return top_levels( s, n );
    }

    // L3 (market-by-order): per-order detail for up to N price levels.
    struct L3Level
    {
        Price px;
        Qty agg;
        std::vector< std::pair< OrderId, Qty > > orders;
    };

    std::vector< L3Level > snapshot_L3 (
            Side s
        ,   std::size_t n_levels
        ,   std::size_t n_orders_per_level = static_cast< std::size_t >( -1 )
    ) const
    {
        std::vector< L3Level > out;
        out.reserve( n_levels );
        if ( s == Side::Bid )
        {
            for (   auto it = m_bids.begin();
                    it != m_bids.end() && out.size() < n_levels;
                    ++it
            )
            {
                const Level &lvl = it->second;
                L3Level d{ lvl.px, lvl.agg, {} };

                std::size_t k = 0;
                for (   auto oit = lvl.fifo.begin();
                        oit != lvl.fifo.end() && k < n_orders_per_level;
                        ++oit, ++k
                )
                {
                    d.orders.emplace_back( oit->id, oit->qty );
                }

                out.push_back( std::move( d ) );
            }
        }
        else
        {
            for (   auto it = m_asks.begin();
                    it != m_asks.end() && out.size() < n_levels;
                    ++it
            )
            {
                const Level &lvl = it->second;
                L3Level d{ lvl.px, lvl.agg, {} };
                std::size_t k = 0;
                for (   auto oit = lvl.fifo.begin();
                        oit != lvl.fifo.end() && k < n_orders_per_level;
                        ++oit, ++k
                )
                {
                    d.orders.emplace_back( oit->id, oit->qty );
                }
                out.push_back(std::move(d));
            }
        }
        return out;
    }

private:

    // price level access/creation
    Level& level_for ( Side s, Price p )
    {
        if ( s == Side::Bid )
        {
            auto [ it, _ ] = m_bids.try_emplace( p, Level{ p, 0, {} } );
            return it->second;
        }
        else
        {
            auto [ it, _ ] = m_asks.try_emplace( p, Level{ p, 0, {} } );
            return it->second;
        }
    }

    void erase_level ( Side s, Price p )
    {
        if ( s == Side::Bid )
        {
            auto it = m_bids.find( p );
            if ( it != m_bids.end() )
                m_bids.erase(it);
        }
        else
        {
            auto it = m_asks.find( p );
            if ( it != m_asks.end() )
                m_asks.erase(it);
        }
    }

    void maybe_erase_level ( Side s, Price p, Level* lvl_ptr )
    {
        if ( lvl_ptr && ( lvl_ptr->agg <= 0 || lvl_ptr->fifo.empty() ) )
        {
            erase_level(s, p);
        }
    }
};

// ------------------------------ Example usage -------------------------------

#include <iostream>
int main ()
{
    OrderBook ob;

    ob.Add(101, Side::Bid, 100, 5);
    ob.Add(102, Side::Bid, 100, 3);
    ob.Add(103, Side::Bid, 101, 3);
    ob.Add(104, Side::Bid, 102, 2);
    ob.Add(201, Side::Ask, 103, 4);

    auto [bb,bq] = ob.best_bid();
    auto [ba,aq] = ob.best_ask();
    std::cout << "BBO: " << bb << " x " << bq << " | " << ba << " x " << aq << "\n";

    ob.Modify(101, 7); // same price, time priority preserved
    ob.Replace(102, Side::Bid, 99, 3); // price change => cancel+new (back of FIFO at 99)

    auto residual = ob.match_market(Side::Bid, 6); // market buy 6, consumes asks FIFO
    std::cout << "Residual: " << residual << "\n";
}
