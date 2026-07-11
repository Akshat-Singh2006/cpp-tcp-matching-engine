#include "OrderBook.h"
#include <iostream>
#include <chrono>
#include <vector>
#include <random>

// comment out the printing part in orderbook.cpp in addorder and processmatches functions.
int main() {
    OrderBook engine;
    std::vector<Order> testOrders;
    int numOrders = 1000000; // 1 Million Orders

    // Pre-generate 1 million random orders so generation time isn't counted
    for(int i = 0; i < numOrders; i++) {
        OrderType type = (i % 2 == 0) ? OrderType::BUY : OrderType::SELL;
        double price = 100.0 + (rand() % 10);
        testOrders.push_back({i, i, type, price, 10});
    }

    std::cout << "Starting Benchmark on 1 Million Orders...\n";

    // START THE CLOCK
    auto start = std::chrono::high_resolution_clock::now();

    // Shove all 1 million orders into the engine as fast as possible
    for(const auto& order : testOrders) {
        engine.addOrder(order);
    }

    // STOP THE CLOCK
    auto end = std::chrono::high_resolution_clock::now();

    // Calculate the Math
    auto totalDuration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
    double averageLatency = (double)totalDuration / numOrders;

    std::cout << "Total Time: " << totalDuration / 1000000.0 << " milliseconds\n";
    std::cout << "Average Latency per Order: " << averageLatency << " nanoseconds\n";

    return 0;
}