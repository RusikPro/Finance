# Finance Engineering Repository

A comprehensive collection of finance engineering building blocks, algorithms, high-frequency trading (HFT) techniques, and educational materials for financial markets.

## 📁 Project Structure

```
├── cpp/                          # C++ implementations
│   ├── common/                   # Shared utilities and headers
│   ├── hft/                      # High-frequency trading components
│   └── orderbook/                # Order book implementations
│       └── standard.cpp          # Standard order book with FIFO matching
├── python/                       # Python scripts and experiments
│   └── trading/                  # Python trading utilities
├── algorithms/                   # Algorithm implementations
├── trading/                      # Trading systems and bots
│   └── bots/                     # Trading bot implementations
├── learning/                     # Educational materials
│   ├── fixed_income/             # Fixed income instruments
│   ├── equities/                 # Equity markets
│   └── derivatives/              # Derivatives pricing and strategies
├── docs/                         # Documentation and guides
├── quick_build.sh               # C++ build script
└── README.md                    # This file
```

## 🚀 Quick Start

### C++ Development

This repository includes a flexible build system for C++ development:

```bash
# Build and run a single C++ file
./quick_build.sh cpp/orderbook/standard.cpp -r

# Build with CMake (for more complex projects)
./quick_build.sh --cmake --release

# Clean build
./quick_build.sh -c cpp/orderbook/standard.cpp
```

**Build Script Features:**
- Direct `g++` compilation for quick prototyping
- CMake support for complex projects
- Automatic detection of Google Test and Benchmark libraries
- Debug/Release build modes
- One-command build and run

### Python Development

Python scripts can be run directly or with virtual environments:

```bash
# Run Python scripts
python3 python/trading/example.py

# Or use pip for dependencies
pip install -r requirements.txt
```

## 📚 Learning Modules

### Fixed Income
- Bond pricing models
- Yield curve analysis
- Duration and convexity
- Credit risk models

### Equities
- Stock valuation models
- Technical analysis
- Portfolio optimization
- Market microstructure

### Derivatives
- Options pricing (Black-Scholes, binomial)
- Greeks calculation
- Volatility modeling
- Risk management

## 🏗️ Core Components

### Order Book Implementation
The `cpp/orderbook/standard.cpp` provides a high-performance order book with:
- Price-time priority matching
- Bid/ask management
- Order lifecycle handling
- Efficient price level aggregation

**Key Features:**
- O(log N) price level operations
- O(1) FIFO queue operations
- Memory-efficient data structures
- Thread-safe design considerations

### Building Blocks
- **Common Utilities**: Shared headers and utilities in `cpp/common/`
- **HFT Components**: Low-latency trading primitives in `cpp/hft/`
- **Algorithm Library**: Reusable financial algorithms in `algorithms/`

## 🤖 Trading Bots

The `trading/bots/` directory contains implementations of:
- Market making strategies
- Arbitrage detection
- Momentum trading
- Mean-reversion systems

## 📖 Documentation

- [API Reference](docs/api.md)
- [Architecture Guide](docs/architecture.md)
- [Performance Benchmarks](docs/benchmarks.md)
- [Contributing Guidelines](docs/contributing.md)

## 🛠️ Development Setup

### Prerequisites
- **C++**: GCC/Clang with C++17 support
- **CMake**: For complex C++ builds
- **Python**: 3.8+ for Python components
- **Git**: For version control

### Optional Dependencies
```bash
# For C++ testing
brew install googletest

# For benchmarking
brew install google-benchmark

# Python packages
pip install numpy pandas matplotlib yfinance
```

## 🔧 Build System

The `quick_build.sh` script provides multiple build modes:

### Direct Compilation
```bash
./quick_build.sh file.cpp -r  # Build and run
./quick_build.sh file.cpp     # Build only
```

### CMake Mode
```bash
./quick_build.sh --cmake      # Configure and build all
./quick_build.sh --cmake file.cpp  # Build specific target
```

### Advanced Options
```bash
./quick_build.sh --release --cmake  # Release build
./quick_build.sh -c --cmake         # Clean build
```

## 📊 Performance

This repository emphasizes performance-critical implementations:
- Low-latency order book operations
- Efficient data structures
- Memory-conscious algorithms
- SIMD optimizations where applicable

## 🤝 Contributing

1. Fork the repository
2. Create a feature branch
3. Add tests for new functionality
4. Ensure all builds pass
5. Submit a pull request

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## ⚠️ Disclaimer

This repository contains educational and research implementations. Not intended for production use without thorough testing and validation. Financial markets involve significant risk.

---

**Last Updated:** August 2025
