#include "falcon/OrderBook.h"

#include <cstdlib>
#include <iostream>
#include <string>

using namespace falcon;

static int failures = 0;

#define CHECK(cond)                                                            \
    do {                                                                       \
        if (!(cond)) {                                                         \
            std::cerr << __FILE__ << ":" << __LINE__ << "  CHECK failed: " #cond \
                      << "\n";                                                 \
            ++failures;                                                        \
        }                                                                      \
    } while (0)

static void restsWhenNoCross() {
    OrderBook b; std::vector<Trade> t;
    b.addLimit({1, Side::Buy, 100, 10}, t);
    b.addLimit({2, Side::Sell, 101, 10}, t);
    CHECK(t.empty());
    CHECK(b.bestBid() == 100);
    CHECK(b.bestAsk() == 101);
    CHECK(b.liveOrders() == 2);
}

static void priceTimePriority() {
    OrderBook b; std::vector<Trade> t;
    b.addLimit({1, Side::Sell, 100, 5}, t);
    b.addLimit({2, Side::Sell, 100, 5}, t);
    b.addLimit({3, Side::Sell, 99, 5}, t);   // better price, arrives last
    b.addLimit({4, Side::Buy, 100, 12}, t);
    CHECK(t.size() == 3);
    CHECK(t[0].sellId == 3 && t[0].price == 99 && t[0].qty == 5);  // best price first
    CHECK(t[1].sellId == 1 && t[1].qty == 5);                      // then earliest
    CHECK(t[2].sellId == 2 && t[2].qty == 2);                      // partial
    CHECK(b.depthAt(Side::Sell, 100) == 3);
    CHECK(!b.bestBid());
}

static void tradesAtRestingPrice() {
    OrderBook b; std::vector<Trade> t;
    b.addLimit({1, Side::Buy, 105, 4}, t);
    b.addLimit({2, Side::Sell, 100, 4}, t);
    CHECK(t.size() == 1 && t[0].price == 105 && t[0].buyId == 1 && t[0].sellId == 2);
}

static void aggressorRemainderRests() {
    OrderBook b; std::vector<Trade> t;
    b.addLimit({1, Side::Sell, 100, 3}, t);
    b.addLimit({2, Side::Buy, 101, 10}, t);
    CHECK(t.size() == 1 && t[0].qty == 3);
    CHECK(b.bestBid() == 101);
    CHECK(b.depthAt(Side::Buy, 101) == 7);
    CHECK(!b.bestAsk());
}

static void cancelWorks() {
    OrderBook b; std::vector<Trade> t;
    b.addLimit({1, Side::Sell, 100, 5}, t);
    b.addLimit({2, Side::Sell, 100, 5}, t);
    CHECK(b.cancel(1));
    CHECK(!b.cancel(1));          // already gone
    CHECK(!b.cancel(42));         // never existed
    b.addLimit({3, Side::Buy, 100, 5}, t);
    CHECK(t.size() == 1 && t[0].sellId == 2);
    CHECK(b.liveOrders() == 0 && b.askLevels() == 0);
}

static void filledOrdersCannotBeCancelled() {
    OrderBook b; std::vector<Trade> t;
    b.addLimit({1, Side::Sell, 100, 5}, t);
    b.addLimit({2, Side::Buy, 100, 5}, t);
    CHECK(!b.cancel(1));
    CHECK(!b.cancel(2));
}

static void rejectsBadInput() {
    OrderBook b; std::vector<Trade> t;
    CHECK(b.addLimit({1, Side::Buy, 100, 5}, t));
    CHECK(!b.addLimit({1, Side::Buy, 100, 5}, t));  // duplicate live id
    CHECK(!b.addLimit({2, Side::Buy, 100, 0}, t));  // zero qty
    CHECK(b.liveOrders() == 1);
}

int main() {
    restsWhenNoCross();
    priceTimePriority();
    tradesAtRestingPrice();
    aggressorRemainderRests();
    cancelWorks();
    filledOrdersCannotBeCancelled();
    rejectsBadInput();
    if (failures) { std::cerr << failures << " check(s) failed\n"; return EXIT_FAILURE; }
    std::cout << "All order book tests passed\n";
}
