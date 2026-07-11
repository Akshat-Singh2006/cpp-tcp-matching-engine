#include "OrderBook.h"
#include "TCPServer.h"
#include <iostream>

int main() {
    std::cout << "Booting Multithreaded Engine...\n";

    // Initialize the TCP Server on Port 8080
    // dont create the orderbook, The singleton handles it.
    TCPServer server(8080);

    // Start listening for incoming connections
    // This blocks the main thread, acting as the primary entry point for network traffic.
    server.start();

    return 0;
}