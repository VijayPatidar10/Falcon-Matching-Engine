# 🦅 Falcon Matching Engine (High-Frequency Trading)

A low-latency, high-throughput Order Matching Engine built from scratch in **Modern C++**. Designed to simulate real-world financial exchanges (like NSE/BSE) using strict Price-Time Priority algorithms.

## 🧠 Architecture & Tech Stack

- **Language:** C++17
- **Build System:** CMake
- **Core Algorithm:** Price-Time Priority Matching
- **Data Structures:** \* `std::map` for maintaining the Order Book (sorted limit prices).
  - `std::queue` / Doubly Linked Lists for O(1) order execution at a specific price level.
- **Architecture:** Supports generic Buy/Sell order types, immediate partial fills, and limit order resting.

## ⚙️ How It Works (The SDE Logic)

The Falcon Engine mimics a real-world Limit Order Book (LOB).

- **Order Entry:** O(log N) insertion time for new price levels using Red-Black Trees (`std::map`), and O(1) for adding to existing price queues.
- **Trade Matching:** The engine constantly crosses the Bid (Buy) and Ask (Sell) spreads. If `Highest Buy >= Lowest Sell`, a trade is immediately executed and logged.

## 🛠️ Build & Run Instructions

1. Clone the repository:
   ```bash
   git clone [https://github.com/VijayPatidar10/Falcon-Matching-Engine.git](https://github.com/VijayPatidar10/Falcon-Matching-Engine.git)
   cd Falcon-Matching-Engine
   ```
