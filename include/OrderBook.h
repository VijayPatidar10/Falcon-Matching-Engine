// include/OrderBook.h

#pragma once

#include <map>
#include <deque>
#include "order.h"

using namespace std;

class OrderBook
{
private:
    map<double, deque<Order>> asks;
    map<double, deque<Order>, greater<double>> bids;

public:
    void processOrder(Order ord);
    void printBook() const;
};
