#include "../include/OrderBook.h"
#include <iostream>

using namespace std;

void OrderBook::processOrder(Order ord) {

    if (ord.isBuy) {

        while (!asks.empty() &&
               ord.quantity > 0 &&
               asks.begin()->first <= ord.price) {

            auto& sellerQueue = asks.begin()->second;

            Order& seller = sellerQueue.front();

            int tradeQty = min(ord.quantity, seller.quantity);

            ord.quantity -= tradeQty;
            seller.quantity -= tradeQty;

            cout << "Trade Executed: "
                 << tradeQty
                 << " shares at "
                 << seller.price
                 << endl;

            if (seller.quantity == 0) {
                sellerQueue.pop_front();
            }

            if (sellerQueue.empty()) {
                asks.erase(asks.begin());
            }
        }

        if (ord.quantity > 0) {
            bids[ord.price].push_back(ord);
        }
    }

    else {

        while (!bids.empty() &&
               ord.quantity > 0 &&
               bids.begin()->first >= ord.price) {

            auto& buyerQueue = bids.begin()->second;

            Order& buyer = buyerQueue.front();

            int tradeQty = min(ord.quantity, buyer.quantity);

            ord.quantity -= tradeQty;
            buyer.quantity -= tradeQty;

            cout << "Trade Executed: "
                 << tradeQty
                 << " shares at "
                 << buyer.price
                 << endl;

            if (buyer.quantity == 0) {
                buyerQueue.pop_front();
            }

            if (buyerQueue.empty()) {
                bids.erase(bids.begin());
            }
        }

        if (ord.quantity > 0) {
            asks[ord.price].push_back(ord);
        }
    }
}
void OrderBook::printBook() const {
    cout << "\n--- CURRENT ORDER BOOK STATUS ---\n";
    
    cout << "ASKS (Sellers waiting):\n";
    for(auto& pair : asks) {
        for(auto& ord : pair.second) {
            cout << "  Price: " << pair.first << " | Pending Qty: " << ord.quantity << "\n";
        }
    }

    cout << "BIDS (Buyers waiting):\n";
    for(auto& pair : bids) {
        for(auto& ord : pair.second) {
            cout << "  Price: " << pair.first << " | Pending Qty: " << ord.quantity << "\n";
        }
    }
    cout << "---------------------------------\n\n";
}