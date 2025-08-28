#!/usr/bin/env python3
"""
Basic Trading Utilities Example

This module provides basic trading utilities and examples for the finance repository.
"""

import numpy as np
import pandas as pd
from typing import List, Tuple, Optional
import yfinance as yf


class SimpleMovingAverage:
    """Simple Moving Average calculator."""

    def __init__(self, period: int = 20):
        self.period = period
        self.prices: List[float] = []

    def add_price(self, price: float) -> None:
        """Add a new price point."""
        self.prices.append(price)
        if len(self.prices) > self.period:
            self.prices.pop(0)

    def get_sma(self) -> Optional[float]:
        """Get the current SMA value."""
        if len(self.prices) < self.period:
            return None
        return sum(self.prices) / len(self.prices)


class BasicPortfolio:
    """Simple portfolio management."""

    def __init__(self, initial_cash: float = 10000.0):
        self.cash = initial_cash
        self.positions = {}  # symbol -> (quantity, avg_price)
        self.history = []

    def buy(self, symbol: str, quantity: int, price: float) -> bool:
        """Buy shares at given price."""
        cost = quantity * price
        if cost > self.cash:
            return False

        self.cash -= cost

        if symbol in self.positions:
            old_qty, old_price = self.positions[symbol]
            new_qty = old_qty + quantity
            new_price = (old_qty * old_price + quantity * price) / new_qty
            self.positions[symbol] = (new_qty, new_price)
        else:
            self.positions[symbol] = (quantity, price)

        self.history.append({
            'action': 'BUY',
            'symbol': symbol,
            'quantity': quantity,
            'price': price,
            'timestamp': pd.Timestamp.now()
        })
        return True

    def sell(self, symbol: str, quantity: int, price: float) -> bool:
        """Sell shares at given price."""
        if symbol not in self.positions:
            return False

        current_qty, _ = self.positions[symbol]
        if quantity > current_qty:
            return False

        proceeds = quantity * price
        self.cash += proceeds

        if quantity == current_qty:
            del self.positions[symbol]
        else:
            self.positions[symbol] = (current_qty - quantity, self.positions[symbol][1])

        self.history.append({
            'action': 'SELL',
            'symbol': symbol,
            'quantity': quantity,
            'price': price,
            'timestamp': pd.Timestamp.now()
        })
        return True

    def get_portfolio_value(self, current_prices: dict) -> float:
        """Calculate total portfolio value."""
        total = self.cash
        for symbol, (qty, _) in self.positions.items():
            if symbol in current_prices:
                total += qty * current_prices[symbol]
        return total


def download_stock_data(symbol: str, period: str = "1y") -> pd.DataFrame:
    """Download historical stock data."""
    try:
        stock = yf.Ticker(symbol)
        data = stock.history(period=period)
        return data
    except Exception as e:
        print(f"Error downloading data for {symbol}: {e}")
        return pd.DataFrame()


def calculate_returns(prices: pd.Series) -> pd.Series:
    """Calculate daily returns from price series."""
    return prices.pct_change().dropna()


def main():
    """Example usage of trading utilities."""
    print("Finance Engineering - Python Trading Example")
    print("=" * 50)

    # Example: Download and analyze stock data
    symbol = "AAPL"
    print(f"Downloading data for {symbol}...")

    data = download_stock_data(symbol, "6mo")
    if not data.empty:
        print(f"Downloaded {len(data)} days of data")
        print(f"Latest price: ${data['Close'].iloc[-1]:.2f}")

        # Calculate returns
        returns = calculate_returns(data['Close'])
        print(".2%")
        print(".2%")

        # Simple moving average example
        sma = SimpleMovingAverage(20)
        for price in data['Close'].tail(30):
            sma.add_price(price)

        current_sma = sma.get_sma()
        if current_sma:
            print(".2f")

    # Portfolio example
    print("\nPortfolio Management Example:")
    portfolio = BasicPortfolio(10000.0)

    # Simulate some trades
    portfolio.buy("AAPL", 10, 150.0)
    portfolio.buy("GOOGL", 5, 2500.0)
    portfolio.sell("AAPL", 5, 160.0)

    print(".2f")
    print(f"Positions: {portfolio.positions}")

    print("\nRecent transactions:")
    for trade in portfolio.history[-3:]:
        print(f"{trade['action']} {trade['quantity']} {trade['symbol']} @ ${trade['price']}")


if __name__ == "__main__":
    main()
