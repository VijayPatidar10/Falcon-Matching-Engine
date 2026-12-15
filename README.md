<div align="center">

# 🦅 Falcon Matching Engine

**A limit order book and matching engine in modern C++ with strict price-time priority.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?style=flat-square&logo=cplusplus&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-3.14%2B-064F8C?style=flat-square&logo=cmake&logoColor=white)
[![CI](https://github.com/VijayPatidar10/Falcon-Matching-Engine/actions/workflows/ci.yml/badge.svg)](https://github.com/VijayPatidar10/Falcon-Matching-Engine/actions/workflows/ci.yml)

**3.6M ops/s · p50 140 ns · p99 ~1 µs** (single core, see [Benchmarks](#-benchmarks))

</div>

---

## ✨ Features

- **Price-time priority (FIFO)**: the best price fills first, and at the same price the earliest order fills first
- **Limit orders** with partial fills. Any remainder rests on the book
- **O(1) cancel** by order id
- **Integer tick prices**, never `double`. Floating-point keys break on values like `0.1 + 0.2`
- **No I/O in the hot path**. Fills are returned as `Trade` records and the caller decides what to log
- Unit tests, a reproducible benchmark, and CI on Linux, macOS and Windows

## 🧠 Design

```
            bids_  std::map<Price, Level, greater>        asks_  std::map<Price, Level, less>
            ┌────────────┐                                ┌────────────┐
  best  →   │ 100.05     │ → [#7 qty 40] → [#9 qty 10]    │ 100.06     │ → [#3 qty 25]       ← best
            │ 100.04     │ → [#2 qty 15]                  │ 100.08     │ → [#5 qty 5] → [#8 qty 60]
            └────────────┘                                └────────────┘
                   Level = std::list<Order>  (FIFO queue, stable iterators)

            index_  std::unordered_map<OrderId, {side, price, list iterator}>   → O(1) cancel
```

| Operation | Complexity | How |
|---|---|---|
| Add to an existing level | O(1) | `push_back` on the level's list |
| Add a new price level | O(log P) | red-black tree insert (`std::map`) |
| Match one fill | O(1) | always at `book.begin()`, front of the FIFO |
| Cancel | O(1) | hash lookup → iterator → `list::erase` |
| Best bid / ask | O(1) | `begin()` of each map |

*P = number of distinct price levels on one side.*

Matching is one template, `match()`, used for both sides with a different "crosses" predicate. Buy and sell logic can't drift apart.

## 🚀 Usage

```cpp
#include "falcon/OrderBook.h"
using namespace falcon;

OrderBook book;
std::vector<Trade> trades;

book.addLimit({1, Side::Sell, 250'000, 5}, trades);   // price in ticks (paise)
book.addLimit({2, Side::Buy,  250'000, 8}, trades);   // fills 5, rests 3

for (const Trade& t : trades)
    std::printf("buy#%llu sell#%llu %u @ %lld\n", t.buyId, t.sellId, t.qty, t.price);

book.cancel(2);
```

## 🛠️ Build & run

Requires a C++17 compiler and CMake 3.14+.

```bash
git clone https://github.com/VijayPatidar10/Falcon-Matching-Engine.git
cd Falcon-Matching-Engine
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release

./build/FalconEngine          # demo
ctest --test-dir build        # unit tests
./build/falcon_bench          # benchmark (pass an op count, default 2,000,000)
```

## 📊 Benchmarks

`falcon_bench` replays 2M synthetic operations: limit orders at ±50 ticks around a fixed mid, and about 30% cancels of random live orders. Each operation is timed on its own.

| Metric | Result |
|---|---|
| Throughput | **~3.6M ops/s** |
| Latency p50 | **140 ns** |
| Latency p99 | **~1.0 µs** |
| Latency p99.9 | **~3.1 µs** |
| Trades generated | 1.09M |

*Release build, GCC 13, one core of a 2.3 GHz Intel Xeon cloud VM. Per-op numbers include about 20 ns of `steady_clock` overhead.*

## ✅ Tests

`tests/test_orderbook.cpp` covers resting without a cross, price-then-time priority, trades at the resting price, an aggressor remainder that rests, cancel (live, filled and unknown ids), and rejecting duplicate ids and zero quantity. Tests also run clean under AddressSanitizer and UBSan.

## 🗺️ Roadmap

- [ ] Pool allocator for orders (removes the `std::list` node allocation per add)
- [ ] Flat array of price levels for a bounded tick range (cache-friendly, O(1) level lookup)
- [ ] Market and IOC / FOK order types, order modify
- [ ] Lock-free SPSC queue between a network gateway thread and the matching thread
- [ ] rdtsc-based timing and a latency histogram

## 📁 Structure

```
include/falcon/   Types.h (Order, Trade, Side), OrderBook.h
src/              OrderBook.cpp, main.cpp (demo)
tests/            unit tests (no framework needed)
bench/            throughput + latency benchmark
```
