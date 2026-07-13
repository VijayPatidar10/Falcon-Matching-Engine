#include "../include/OrderBook.h"
#include <iostream>

using namespace std;

int main()
{

    OrderBook ob;

    ob.processOrder({1, true, 2500.0, 10});

    ob.processOrder({2, false, 2500.0, 5});

    ob.printBook();
    cout << "Engine Executed Successfully!";

    return 0;
}