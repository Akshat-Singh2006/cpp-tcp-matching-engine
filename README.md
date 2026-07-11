C++ Multithreaded TCP Matching Engine

A high-performance, thread-safe financial order matching engine built from scratch in C++. This engine accepts concurrent network connections from multiple clients, parses trading orders, and matches them in real-time using a Price-Time priority algorithm.

🚀 Core Features

TCP Socket Server: Built with raw Winsock2 (POSIX-style) APIs to accept network connections.

Concurrent Threading: Implements a thread-per-client architecture using std::thread, allowing multiple traders to stream orders simultaneously without blocking.

Thread-Safe Order Book: Utilizes std::mutex and std::lock_guard to prevent race conditions during order matching, ensuring memory safety across concurrent threads.

Atomic Operations: Uses std::atomic for lock-free, thread-safe order ID generation.

Heaps/Priority Queues: Matches BUY and SELL orders in O(log N) time using optimized Max-Heaps and Min-Heaps.

📊 Performance Benchmarks

This engine was rigorously stress-tested on consumer hardware (Intel laptop architecture) to prove both algorithmic efficiency and mutex lock stability under heavy load.

Algorithmic Latency (In-Memory): ~457 nanoseconds per order. Benchmarked by processing 1,000,000 pre-allocated synthetic orders directly through the priority queues using high-resolution std::chrono profiling.

Networked Concurrency Throughput: 1,300+ Orders Per Second (OPS). Benchmarked via a Python test suite spawning 50 simultaneous client threads violently spamming the TCP socket over localhost, maintaining 0 dropped packets and absolute lock safety.

🧠 Architecture

The TCP Acceptor (Main Thread): Listens on port 8080. When a client completes the TCP 3-way handshake, it spawns a detached background thread to handle their stream.

Client Threads (Producers): Maintain a persistent connection, buffering network streams to handle TCP fragmentation, parsing string payloads (e.g., 101 BUY 100.50 50), and safely pushing them to the shared Engine.

The Matching Engine (Consumer): A dedicated background thread managed via std::condition_variable that safely locks the OrderBook, evaluates cross-spreads, executes trades, and updates quantities.

🛠️ Tech Stack

Language: C++17

Concurrency: <thread>, <mutex>, <atomic>, <condition_variable>

Networking: <winsock2.h> (TCP/IPv4)

Data Structures: std::priority_queue, std::vector, std::string

💻 How to Run & Test (Windows / MinGW)

1. Compile and Start the Production Server

g++ src/main.cpp src/OrderBook.cpp src/TCPServer.cpp -o matching_engine.exe -Iinclude -lws2_32
.\matching_engine.exe




2. Manual Testing (Telnet)

Open a new terminal and connect as a client:

telnet localhost 8080




Send orders in the following format: <ClientId> <BUY/SELL> <Price> <Quantity>

101 BUY 100.50 50
102 SELL 100.50 50




3. Concurrency Stress Test (Python Swarm)

With the C++ server running, open a new terminal and execute the Python stress test to simulate 50 concurrent traders executing rapid-fire orders:

python Tests/stress_test.py




4. Nanosecond Latency Benchmark

To bypass the network layer and test the raw algorithmic speed of the C++ heaps:

g++ Tests/benchmark.cpp src/OrderBook.cpp -Iinclude -o bench.exe
.\bench.exe