#pragma once
#include "OrderBook.h"
#include<string>
#include<atomic>
#include <winsock2.h> // WINDOWS SOCKETS 

class TCPServer {
private:
    int port;
    OrderBook& orderBook; // reference to the engine.
    std::atomic<int> nextOrderId; // automatically generates order ID_s (1, 2, 3 ....)

    // helper to turn a string into an order struct. ("101 BUY 100.50 50")->example
    void parseAndAddOrder(const std::string& data);

    // The multithreaded worker method that handles individual client streams
    void handleClient(SOCKET client_socket);

public:
    TCPServer(int port, OrderBook& book); // Constructor

    void start(); // The main listening loop
};