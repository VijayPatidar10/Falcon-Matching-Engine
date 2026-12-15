// Small demo: two sellers at the same price, one aggressive buyer.
// Shows price-time priority, a partial fill, and a cancel.

#include "falcon/OrderBook.h"

#include <iostream>

using namespace falcon;

static void print(const std::vector<Trade>& trades) {
    for (const Trade& t : trades)
        std::cout << "  TRADE  buy#" << t.buyId << " sell#" << t.sellId
                  << "  " << t.qty << " @ " << t.price << "\n";
}

int main() {
    OrderBook book;
    std::vector<Trade> trades;

    book.addLimit({1, Side::Sell, 250'000, 5}, trades);  // 2500.00 in paise
    book.addLimit({2, Side::Sell, 250'000, 5}, trades);  // same price, later in time
    book.addLimit({3, Side::Sell, 250'100, 10}, trades);

    std::cout << "Buy 8 @ 2500.00\n";
    book.addLimit({4, Side::Buy, 250'000, 8}, trades);
    print(trades);  // fills #1 fully (first in time), then 3 from #2

    std::cout << "Cancel #3\n";
    book.cancel(3);

    std::cout << "Best ask: " << *book.bestAsk()
              << "  depth: " << book.depthAt(Side::Sell, *book.bestAsk())
              << "  live orders: " << book.liveOrders() << "\n";
}
