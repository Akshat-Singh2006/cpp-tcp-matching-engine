#pragma once
#include "OrderBook.h"
#include <string>
#include <atomic>
#include <winsock2.h> // WINDOWS SOCKETS 

class TCPServer {
private:
    int port;
    std::atomic<int> nextOrderId; // automatically generates order IDs
    std::atomic<bool> isRunning;  // Flag for graceful shutdown

    // Passed the clientSocket so the parser can send a success message back
    void parseAndAddOrder(const std::string& data, SOCKET clientSocket);

    // The multithreaded worker method that handles individual client streams
    void handleClient(SOCKET client_socket);

public:
    TCPServer(int port); // Constructor (No OrderBook reference here anymore)
    ~TCPServer();        // Destructor to clean up winsock

    void start(); // The main listening loop
    void stop();  // Safely triggers the server to shut down
};