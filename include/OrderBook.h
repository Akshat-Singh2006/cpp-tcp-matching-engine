#pragma once // prevents the file from being included multiple times in different files
#include<iostream>
#include<vector>
#include<queue>
#include<mutex>                 // std::mutex, std::lock_guard, std::unique_lock
#include<thread>                // std::thread
#include<condition_variable>    
#include<atomic>

// either the person is a buyer or a seller.
enum class OrderType {BUY, SELL};

struct Order {
    int orderId;
    int clientId;
    OrderType type;
    double price;
    int quantity;
};

// highest buyer is top priority --> maxheap
struct BuyComparator {
    bool operator()(const Order &a, const Order &b) const {
        if(a.price == b.price) {
            // following a first come first serve policy in this scenario.
            return a.orderId > b.orderId;
        }
        return a.price < b.price;
    }
};

// lowest seller is top priority --> minheap
struct SellComparator {
    bool operator()(const Order &a, const Order &b) const {
        if(a.price == b.price) {
            // following a first come first serve policy in this scenario.
            return a.orderId > b.orderId;
        }
        return a.price > b.price;
    }
};

class OrderBook {
private:
    // users dont need to know about how heaps are working
    std::priority_queue<Order, std::vector<Order>, BuyComparator> buyBook;
    std::priority_queue<Order, std::vector<Order>, SellComparator> sellBook;

    // synchronization prmitives
    std::mutex bookMutex;
    std::condition_variable matchCondVar;
    std::thread matchingThread;
    std::atomic<bool> isRunning;

    // this function that runs continuously in background
    void processMatches();

public:
    OrderBook(); // constructor to launch thread.
    ~OrderBook(); // destructor to join thread safely.
    
    void addOrder(const Order& order);
    void printStatus(); // for debugging
};