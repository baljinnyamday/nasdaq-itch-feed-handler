# NASDAQ ITCH 5.0 Feed Handler

A high-performance, zero-copy market data feed handler for NASDAQ TotalView-ITCH 5.0 protocol. Built with modern C++23 for ultra-low latency order book reconstruction.

## Performance Targets

| Metric     | Target                     |
| ---------- | -------------------------- |
| Throughput | >5,000,000 messages/second |
| Latency    | <500 nanoseconds/message   |

## Features

- **Zero-copy parsing** — Messages are interpreted directly from mmap'd buffers via `reinterpret_cast`
- **No heap allocation on hot path** — Pre-allocated data structures, no runtime memory allocation during message processing
- **Full ITCH 5.0 support** — All 22 message types with packed structs matching the spec exactly
- **Order book management** — Add, delete, cancel, execute, and replace operations
- **C++23** — Uses `std::byteswap`, `std::expected`, `std::print`, and `[[likely]]/[[unlikely]]` hints

## Architecture

```
┌─────────────┐     ┌─────────────┐     ┌─────────────┐
│ MmapReader  │────▶│ ITCHParser  │────▶│  OrderBook  │
└─────────────┘     └─────────────┘     └─────────────┘
      │                   │
   mmap'd             zero-copy
   buffer             reinterpret_cast
```

### Components

| Component         | Description                                           |
| ----------------- | ----------------------------------------------------- |
| `MmapReader`      | Memory-mapped file reader with RAII semantics         |
| `ITCHParser`      | Zero-copy message parser with callback-based dispatch |
| `OrderBook`       | Hash-indexed order storage with O(1) lookup           |
| `MarketDataUtils` | Byte swapping, price conversion, timestamp handling   |
| `itch_messages.h` | Packed structs for all ITCH 5.0 message types         |

## Requirements

- **Compiler**: GCC 13+, Clang 16+, or MSVC 2022+ (C++23 support required)
- **CMake**: 3.20+
- **Platform**: Linux, macOS (POSIX mmap required)

## Quick Start

```bash
# Clone
git clone https://github.com/yourusername/nasdaq-itch-feed-handler.git
cd nasdaq-itch-feed-handler

# Build (Release)
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release
cmake --build build -j

# Run
./build/itch_engine <itch_data_file>
```

### Example Output

```
Loaded file: data/01302020.NASDAQ_ITCH50 (8234567890 bytes)

=== Results ===
Messages parsed: 234567890
Active orders:   125432
Time:            45.123 ms
Throughput:      5.20 M msg/sec
Latency:         192.4 ns/msg
```

## Build Options

```bash
# Release build (optimized, -O3 -march=native)
cmake -B build -S . -DCMAKE_BUILD_TYPE=Release

# Debug build
cmake -B build -S . -DCMAKE_BUILD_TYPE=Debug

# Debug with sanitizers (ASan + UBSan)
cmake -B build -S . -DCMAKE_BUILD_TYPE=Debug -DSANITIZE=ON

# Skip tests
cmake -B build -S . -DBUILD_TESTS=OFF
```

## Testing

```bash
# Run all tests
ctest --test-dir build

# Run specific test with output
ctest --test-dir build -R test_structs -V

# Run with sanitizers
cmake -B build -S . -DCMAKE_BUILD_TYPE=Debug -DSANITIZE=ON
cmake --build build -j
ctest --test-dir build
```

## Data Sources

ITCH data files can be obtained from:

- [NASDAQ TotalView-ITCH Historical Data](https://www.nasdaq.com/solutions/nasdaq-totalview)
- [QuantQuote](https://quantquote.com/historical-stock-data)
- Sample data from trading competitions

Place `.itch` files in the `data/` directory.

## References

- [NASDAQ TotalView-ITCH 5.0 Specification](https://www.nasdaqtrader.com/content/technicalsupport/specifications/dataproducts/NQTVITCHspecification.pdf)
- [ITCH Protocol Documentation](https://nasdaqtrader.com/Trader.aspx?id=ITCH)

## License

MIT License. See [LICENSE](LICENSE) for details.
