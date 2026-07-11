#include "OrderBook.h"
#include<algorithm>

// Constructor initialization
OrderBook::OrderBook() : isRunning(true) {
    // spawn the thread which will run processMatches.
    matchingThread = std::thread(&OrderBook::processMatches, this);
}

// Destructor: clean up the thread before object is destroyed.
OrderBook::~OrderBook() {
    isRunning = false;
    matchCondVar.notify_all(); // wake up the thread so it can exit.
    if(matchingThread.joinable()) {
        matchingThread.join();
    }
}

void OrderBook::addOrder(const Order& order) {
    {
        // Critical section: lock the heaps before pushing.
        std::lock_guard<std::mutex> lock(bookMutex);
        if(order.type == OrderType::BUY) {
            buyBook.push(order);
        }
        else {
            sellBook.push(order);
        }
        // --comment this out for benchmarking--
        std::cout << "Added Order ID: " << order.orderId << " | "
                << (order.type == OrderType::BUY ? "BUY" : "SELL")
                << " | Price: $" << order.price << " | Qty: " << order.quantity << "\n";
    }   // lock guard goes out of scope here so mutex gets released.   
    
    // wake up the sleeping background thread to look for a match.
    matchCondVar.notify_one();
}

void OrderBook::processMatches() {

    while(isRunning){

        std::unique_lock<std::mutex> lock(bookMutex);

        // put the thread to sleep until a new order arrives.
        matchCondVar.wait(lock, [this] {
            return !isRunning || (!buyBook.empty() && !sellBook.empty()); // wait till any of the two heaps is empty.
        });

        if(!isRunning) break; // woke up just to shut down.

        // try to match as many orders as possible. (Core matching logic is now fully thread safe)
        while(!buyBook.empty() && !sellBook.empty()) {
            // look at the highest bidder and lowest seller.
            Order topBuy = buyBook.top();
            Order topSell = sellBook.top();

            if(topBuy.price >= topSell.price) {
                // determine how many units can be traded.
                int tradeQuantity = std::min(topBuy.quantity, topSell.quantity);

                // decide the final price according to who came first.
                double executePrice = (topBuy.orderId < topSell.orderId) ? topBuy.price : topSell.price;

                // --comment this out for benchmark--
                std::cout << "Trade Executed: " << tradeQuantity 
                        << " units at $" << executePrice // deal at the decided price.
                        << " (Buyer ID: " << topBuy.clientId
                        << " | Seller ID: " << topSell.clientId << ")\n";

                // pop both orders.
                buyBook.pop();
                sellBook.pop();

                // check if buyer wants more quantities or seller wants to sell more quantities.
                topBuy.quantity -= tradeQuantity;
                topSell.quantity -= tradeQuantity;
                if(topBuy.quantity > 0) {
                    buyBook.push(topBuy);
                }
                if(topSell.quantity > 0) {
                    sellBook.push(topSell);
                }
            }
            else {
                // no buyer can buy the lowest possible price so no further matches are possible currently.
                break;
            }
        }
    }
}

void OrderBook::printStatus(){
    // we must also lock when reading the status to prevent reading while writing.
    std::lock_guard<std::mutex> lock(bookMutex);
    std::cout << "---Order Book Status--- \n"
              << "Top Buy Price: $" << (buyBook.empty() ? 0 : buyBook.top().price) << "\n"
              << "Top Sell Price: $" << (sellBook.empty() ? 0 : sellBook.top().price) << "\n"
              << "---------------\n";
}