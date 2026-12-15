#include "falcon/OrderBook.h"

#include <algorithm>

namespace falcon {

template <class Book, class Crosses>
void OrderBook::match(Order& incoming, Book& book, Crosses crosses, std::vector<Trade>& trades) {
    while (incoming.qty > 0 && !book.empty()) {
        auto levelIt = book.begin();
        if (!crosses(levelIt->first)) break;

        Level& level = levelIt->second;
        while (incoming.qty > 0 && !level.empty()) {
            Order& resting = level.front();
            const Quantity fill = std::min(incoming.qty, resting.qty);

            const bool incomingIsBuy = incoming.side == Side::Buy;
            trades.push_back(Trade{
                incomingIsBuy ? incoming.id : resting.id,
                incomingIsBuy ? resting.id : incoming.id,
                levelIt->first,
                fill});

            incoming.qty -= fill;
            resting.qty  -= fill;

            if (resting.qty == 0) {
                index_.erase(resting.id);
                level.pop_front();
            }
        }
        if (level.empty()) book.erase(levelIt);
    }
}

template <class Book>
void OrderBook::rest(const Order& order, Book& book) {
    Level& level = book[order.price];
    level.push_back(order);
    index_.emplace(order.id, Locator{order.side, order.price, std::prev(level.end())});
}

bool OrderBook::addLimit(const Order& order, std::vector<Trade>& trades) {
    if (order.qty == 0 || index_.count(order.id) != 0) return false;

    Order incoming = order;
    if (incoming.side == Side::Buy) {
        match(incoming, asks_, [&](Price ask) { return ask <= incoming.price; }, trades);
        if (incoming.qty > 0) rest(incoming, bids_);
    } else {
        match(incoming, bids_, [&](Price bid) { return bid >= incoming.price; }, trades);
        if (incoming.qty > 0) rest(incoming, asks_);
    }
    return true;
}

bool OrderBook::cancel(OrderId id) {
    auto found = index_.find(id);
    if (found == index_.end()) return false;

    const Locator loc = found->second;
    index_.erase(found);

    auto erase = [&](auto& book) {
        auto levelIt = book.find(loc.price);
        levelIt->second.erase(loc.it);
        if (levelIt->second.empty()) book.erase(levelIt);
    };
    if (loc.side == Side::Buy) erase(bids_); else erase(asks_);
    return true;
}

std::optional<Price> OrderBook::bestBid() const {
    if (bids_.empty()) return std::nullopt;
    return bids_.begin()->first;
}

std::optional<Price> OrderBook::bestAsk() const {
    if (asks_.empty()) return std::nullopt;
    return asks_.begin()->first;
}

Quantity OrderBook::depthAt(Side side, Price price) const {
    auto sum = [&](const auto& book) -> Quantity {
        auto it = book.find(price);
        if (it == book.end()) return 0;
        Quantity total = 0;
        for (const Order& o : it->second) total += o.qty;
        return total;
    };
    return side == Side::Buy ? sum(bids_) : sum(asks_);
}

} // namespace falcon
