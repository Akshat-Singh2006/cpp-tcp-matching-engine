#include "OrderBook.h"
#include<iostream>
#include <chrono> // For std::this_thread::sleep_for


// standard producer consumer problem.
int main() {
    std::cout << "Booting Multithreaded Engine...\n";
    OrderBook engine; // Constructor automatically gets the background thread.

    // Main thread acts as "producer".
    engine.addOrder({1, 101, OrderType::SELL, 100.50, 50});
    engine.addOrder({2, 102, OrderType::SELL, 102.00, 30});
    engine.addOrder({3, 103, OrderType::SELL, 99.00, 20});

    // Let the main thread sleep for a tiny fraction to see the engine wait safely
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    engine.printStatus();

    // add an aggressive buyer
    engine.addOrder({4, 201, OrderType::BUY, 101.00, 60});// should buy 20 units from seller 3 and 40 units from seller 1.

    // Give the background thread time to wake up, match, and print before main() exits
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    engine.printStatus();

    std::cout << "Shutting down engine safely...\n";

    return 0;
}