#pragma once

#include "falcon/Types.h"

#include <cstddef>
#include <functional>
#include <list>
#include <map>
#include <optional>
#include <unordered_map>
#include <vector>

namespace falcon {

// Limit order book with strict price-time priority.
//
//   add     O(log P) for a new price level, O(1) for an existing one
//   cancel  O(1) amortised (hash lookup + list erase), O(log P) if the level empties
//   match   O(1) per fill
//
// P = number of distinct price levels on one side.
class OrderBook {
public:
    // Adds a limit order, matching it against the opposite side first.
    // Fills are appended to `trades`. Any remainder rests on the book.
    // Returns false (and does nothing) if the id is already live or qty == 0.
    bool addLimit(const Order& order, std::vector<Trade>& trades);

    // Removes a resting order. Returns false if the id is not on the book.
    bool cancel(OrderId id);

    std::optional<Price> bestBid() const;
    std::optional<Price> bestAsk() const;

    // Total resting quantity at one price on one side.
    Quantity depthAt(Side side, Price price) const;

    std::size_t liveOrders() const { return index_.size(); }
    std::size_t bidLevels() const { return bids_.size(); }
    std::size_t askLevels() const { return asks_.size(); }

private:
    using Level = std::list<Order>;   // FIFO queue at one price; stable iterators
    using Bids  = std::map<Price, Level, std::greater<Price>>;  // best = highest
    using Asks  = std::map<Price, Level, std::less<Price>>;     // best = lowest

    struct Locator {
        Side            side;
        Price           price;
        Level::iterator it;
    };

    template <class Book, class Crosses>
    void match(Order& incoming, Book& book, Crosses crosses, std::vector<Trade>& trades);

    template <class Book>
    void rest(const Order& order, Book& book);

    Bids bids_;
    Asks asks_;
    std::unordered_map<OrderId, Locator> index_;
};

} // namespace falcon
