#pragma once

#include <cstdint>

namespace falcon {

// Prices are integer ticks (e.g. paise / cents), never floating point.
// Using double as a map key breaks on values like 0.1 + 0.2 and is a
// classic red flag in exchange code.
using Price    = std::int64_t;
using Quantity = std::uint32_t;
using OrderId  = std::uint64_t;

enum class Side : std::uint8_t { Buy, Sell };

struct Order {
    OrderId  id;
    Side     side;
    Price    price;
    Quantity qty;
};

struct Trade {
    OrderId  buyId;
    OrderId  sellId;
    Price    price;   // always the resting order's price
    Quantity qty;
};

} // namespace falcon
