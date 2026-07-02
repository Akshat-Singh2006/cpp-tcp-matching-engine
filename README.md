C++ Multithreaded TCP Matching Engine

A high-performance, thread-safe financial order matching engine built from scratch in C++. This engine accepts concurrent network connections from multiple clients, parses trading orders, and matches them in real-time using a Price-Time priority algorithm.

🚀 Core Features

TCP Socket Server: Built with raw Winsock2 (POSIX-style) APIs to accept network connections.

Concurrent Threading: Implements a thread-per-client architecture using std::thread, allowing multiple traders to stream orders simultaneously without blocking.

Thread-Safe OrderBook: Utilizes std::mutex and std::lock_guard to prevent race conditions during order matching, ensuring memory safety across concurrent threads.

Atomic Operations: Uses std::atomic for lock-free, thread-safe order ID generation.

Heaps/Priority Queues: Matches BUY and SELL orders in $O(\log n)$ time using optimized Max-Heaps and Min-Heaps.

🧠 Architecture

The TCP Acceptor (main thread): Listens on port 8080. When a client completes the TCP 3-way handshake, it spawns a detached background thread to handle their stream.

Client Threads: Maintain a persistent connection, buffering network streams to handle TCP fragmentation, parsing string payloads (e.g., 101 BUY 100.50 50), and pushing them to the shared Engine.

The Matching Engine: A background thread that safely locks the OrderBook, evaluates cross-spreads, executes trades, and updates quantities.

🛠️ Tech Stack

Language: C++14 / C++17

Concurrency: <thread>, <mutex>, <atomic>

Networking: winsock2.h (TCP/IPv4)

Data Structures: std::priority_queue, std::vector, std::string

💻 How to Run (Windows / MinGW)

1. Compile the engine:

g++ src/main.cpp src/OrderBook.cpp src/TCPServer.cpp -o matching_engine.exe -Iinclude -lws2_32


2. Start the server:

./matching_engine.exe


3. Connect as a client (via multiple terminals):

telnet localhost 8080


4. Send an order format:
<ClientId> <BUY/SELL> <Price> <Quantity>

101 BUY 100.50 50
102 SELL 100.50 50
