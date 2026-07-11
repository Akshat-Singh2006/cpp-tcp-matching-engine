#include "TCPServer.h"
#include <iostream>
#include <sstream> // to convert a string into a data stream.
#include <vector>
#include <thread>
#include <cstring> // required for memset()

// Tell the compiler to link the Windows network library
#pragma comment(lib, "ws2_32.lib")

// constructor
TCPServer::TCPServer(int port, OrderBook& book) : port(port), orderBook(book), nextOrderId(1) {}

void TCPServer::parseAndAddOrder(const std::string& data) {
    std::istringstream iss(data); // "iss" is the data stream for the string 'data'. now it can treated as an input stream.
    int clientId;
    std::string typeStr;
    double price;
    int quantity;

    // clients are expected to send space-separated text: "101 BUY 100.50 50".
    if(iss >> clientId >> typeStr >> price >> quantity) {
        OrderType type = (typeStr == "BUY") ? OrderType::BUY : OrderType::SELL;
        int id = nextOrderId++; // Thread-safe atomic increment
        
        // Push to the Engine
        orderBook.addOrder({id, clientId, type, price, quantity});
    } 
    else {
        std::cerr << "Failed to parse order: " << data << "\n";
    }
}

// This runs in an infinite loop for EACH client on a separate background thread
void TCPServer::handleClient(SOCKET client_socket) {
    std::cout << "\n--- New Client Connected on Thread " << std::this_thread::get_id() << " ---\n";
    
    char buffer[1024];
    std::string clientBuffer = ""; // <--- THE WAITING ROOM

    // Keep the TCP connection alive so the client can stream multiple orders
    while(true) {
        memset(buffer, 0, sizeof(buffer)); // Clear buffer before reading
        
        // This recv() will block THIS thread, but the main server keeps running!
        int valread = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        
        if(valread > 0) {
            // Put the new keystrokes into the waiting room
            clientBuffer += buffer; 
            
            // Check if the user finally pressed ENTER (\n)
            size_t pos;
            while((pos = clientBuffer.find('\n')) != std::string::npos) {
                // Extract the completed sentence (from start to the \n)
                std::string fullOrder = clientBuffer.substr(0, pos);
                
                // Remove it from the waiting room so we can start fresh for the next order
                clientBuffer.erase(0, pos + 1); 
                
                // Clean up trailing carriage returns (\r) sent by Windows Telnet
                fullOrder.erase(fullOrder.find_last_not_of(" \r\t") + 1); 
                
                if (!fullOrder.empty()) {
                    std::cout << "[Thread " << std::this_thread::get_id() << "] Received Full Order: " << fullOrder << "\n";
                    
                    parseAndAddOrder(fullOrder);

                    std::string ack = "Order accepted by matching engine.\n";
                    send(client_socket, ack.c_str(), ack.length(), 0);
                }
            }
        }
        else if(valread == 0) {
            // Client intentionally closed the connection
            std::cout << "[Thread " << std::this_thread::get_id() << "] Client disconnected gracefully.\n";
            break; 
        }
        else {
            // Socket error or unexpected drop
            std::cerr << "[Thread " << std::this_thread::get_id() << "] Client connection lost.\n";
            break;
        }
    }

    // Only close the socket when the while loop breaks (client disconnected)
    closesocket(client_socket);
}

void TCPServer::start() {
    // 1. WINDOWS ONLY: Turn on the network card (WSAStartup)
    WSADATA wsaData;
    if(WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed.\n";
        return;
    }

    // 2. Create the Socket (IPv4, TCP)
    SOCKET server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(server_fd == INVALID_SOCKET) {
        std::cerr << "Socket creation failed.\n";
        WSACleanup();
        return;
    }

    // 3. Assign the Phone Number (Bind)
    struct sockaddr_in address; // stores IP + Port
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Listen on all IPs 
    address.sin_port = htons(port);       // Convert port to network byte order

    if(bind(server_fd, (struct sockaddr*)&address, sizeof(address)) == SOCKET_ERROR) {
        std::cerr << "Bind failed.\n";
        closesocket(server_fd);
        WSACleanup();
        return;
    }

    // 4. Turn on the Ringer (Listen)
    if(listen(server_fd, 10) == SOCKET_ERROR) {
        std::cerr << "Listen failed.\n";
        closesocket(server_fd);
        WSACleanup();
        return;
    }

    std::cout << "TCP Server is live! Listening on port " << port << "...\n";
    std::cout << "Send orders format: <ClientId> <BUY/SELL> <Price> <Quantity>\n";

    // 5. The Acceptor Loop (Keeps server alive forever)
    while(true) {
        struct sockaddr_in client_addr;
        int addrlen = sizeof(client_addr);
        
        // This blocks until a client completes the 3-Way Handshake
        SOCKET client_socket = accept(server_fd, (struct sockaddr*)&client_addr, &addrlen);
        if(client_socket == INVALID_SOCKET) continue;

        // Spawn a new background thread, give it the client's socket, and immediately detach it 
        // so the main loop can go back to waiting for the NEXT client instantly.
        std::thread(&TCPServer::handleClient, this, client_socket).detach();
    }

    closesocket(server_fd);
    WSACleanup();
}