#include "OrderBook.h"
#include "TCPServer.h"
#include <iostream>

int main() {
    std::cout << "Booting Multithreaded Engine...\n";
    
    // 1. Initialize Thread-Safe OrderBook
    // The background matching thread starts immediately upon construction.
    OrderBook engine; 

    // 2. Initialize the TCP Server on Port 8080
    // We pass a reference to 'engine' so the server can push orders into it.
    TCPServer server(8080, engine);

    // 3. Start listening for incoming connections
    // This blocks the main thread, acting as the primary entry point for network traffic.
    server.start();

    return 0;
}