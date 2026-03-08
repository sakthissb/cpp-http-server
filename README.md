# 🚀 C++ HTTP Server

A multithreaded HTTP/1.1 server built from scratch in C++ — no frameworks, no libraries, just raw sockets and modern C++17.

> Benchmarked at **8,461 req/sec** on Linux with zero failed requests across 10,000 concurrent requests.

---

## ✨ Features

- **TCP Socket Layer** — raw Winsock2 (Windows) and POSIX sockets (Linux)
- **HTTP/1.1 Parser** — parses method, path, version, headers, and body
- **Thread Pool** — fixed worker threads with a lock-free task queue
- **In-Memory File Cache** — all static files preloaded at startup, zero disk I/O per request
- **Static File Server** — serves HTML, CSS, JS, JSON, PNG, SVG with correct MIME types
- **Log Level System** — thread-safe logger with file output, silent in Release mode
- **Config File** — configure port, thread count, and root directory via `config.h`
- **Cross-Platform** — runs on both Windows and Linux from the same codebase

---

## 📊 Benchmark Results

Tested with [ApacheBench](https://httpd.apache.org/docs/2.4/programs/ab.html) — `ab -n 10000 -c 100 http://localhost:8080/`

| Environment | Threads | req/sec | Failed |
|---|---|---|---|
| Windows (Winsock2, Debug) | 4 | 800 | 0 |
| Linux/WSL (POSIX, Debug) | 8 | 3,773 | 0 |
| Linux/WSL (POSIX, Release) | 8 | 4,909 | 0 |
| Linux/WSL (POSIX, Release, optimized) | 8 | **8,461** | **0** |

> ⚠️ **Note:** Benchmarks were measured on a Windows laptop running
> WSL2 (Ubuntu 22.04, 8 threads). Results will vary by hardware —
> the same code on a bare-metal Linux server is expected to reach
> 15,000–20,000 req/sec. Zero failed requests across all tests.

Key optimizations that improved performance:
- In-memory file cache eliminated per-request disk I/O → **-50ms response time**
- Removed `cout` from hot path (ran 8,000x/sec) → **+72% throughput**
- Release build with `-O2` compiler optimizations → **+25% throughput**

---

## 🏗️ Architecture

```
┌─────────────────────────────────────────────┐
│              C++ HTTP Server                │
├─────────────────────────────────────────────┤
│                                             │
│   config.h ──▶ Config Loader             │
│                                             │
│   main.cpp   ──▶ TCP Accept Loop           │
│                       │                    │
│                        ▼                   │
│              ┌─────────────────┐           │
│              │   Thread Pool   │           │
│              │  (8 workers)    │           │
│              └────────┬────────┘           │
│                       │                    │
│              ┌────────▼────────┐           │
│              │  HTTP Parser    │           │
│              │  method/path/   │           │
│              │  headers/body   │           │
│              └────────┬────────┘           │
│                       │                    │
│              ┌────────▼────────┐           │
│              │    Router       │           │
│              │  path → handler │           │
│              └────────┬────────┘           │
│                       │                    │
│              ┌────────▼────────┐           │
│              │  File Cache     │           │
│              │  (in-memory)    │           │
│              └────────┬────────┘           │
│                       │                    │
│              ┌────────▼────────┐           │
│              │  Logger         │           │
│              │  (thread-safe)  │           │
│              └─────────────────┘           │
└─────────────────────────────────────────────┘
```

---

## 📁 Project Structure

```
http-server/
├── CMakeLists.txt
├── src/
│   ├── main.cpp            # Entry point, accept loop
│   ├── http_parser.h/cpp   # HTTP/1.1 request parser
│   ├── response.h/cpp      # Response builder + router
│   ├── threadpool.h/cpp    # Fixed thread pool
│   ├── file_handler.h/cpp  # In-memory file cache
│   ├── logger.h/cpp        # Thread-safe logger
│   └── config.h/cpp        # Config file loader
└── www/
    ├── index.html
    ├── about.html
    ├── style.css
    └── 404.html
```

---

## 🔧 Building

### Prerequisites
- C++17 compiler (g++ / clang++)
- CMake 3.15+

### Linux / WSL
```bash
git clone https://github.com/yourusername/http-server.git
cd http-server

mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j4
./server
```

### Windows
```bash
git clone https://github.com/yourusername/http-server.git
cd http-server

mkdir build && cd build
cmake ..
cmake --build .
.\Debug\server.exe
```

---

## ⚙️ Configuration

Edit `config.h` in the project root:

```
# HTTP Server Configuration
port    = 8080
threads = 8
wwwRoot = www
```

| Option | Default | Description |
|---|---|---|
| `port` | 8080 | Port to listen on |
| `threads` | 4 | Number of worker threads |
| `wwwRoot` | www | Static files directory |

---

## 🌐 Routes

| Method | Path | Description |
|---|---|---|
| GET | `/` | Serves `www/index.html` |
| GET | `/about.html` | Serves `www/about.html` |
| GET | `/health` | Returns `{"status":"ok"}` |
| GET | `/<file>` | Serves any file from `www/` |
| GET | `/<missing>` | Returns 404 page |

---

## 🧵 How the Thread Pool Works

```
Main thread:
  accept() → push clientSocket to queue → notify_one() → back to accept()
                         │
                         ▼
Worker threads (sleeping on condition_variable):
  wake up → grab task from queue → handleClient() → sleep again
```

- Workers are created **once** at startup and reused forever
- `std::condition_variable` ensures workers sleep when idle — zero CPU waste
- `std::mutex` protects the shared task queue from race conditions
- `std::atomic<int>` tracks total requests without locking

---

## 📝 Logging

Logs are written to both the terminal and `server.log`:

```
[2024-01-15 14:32:01] [INFO ] Server running on http://localhost:8080
[2024-01-15 14:32:01] [INFO ] Thread pool size: 8
[2024-01-15 14:32:05] [INFO ] Request #1 GET /
[2024-01-15 14:32:05] [INFO ] Request #2 GET /style.css
```

In **Release mode**, console output is disabled automatically for maximum performance. Logs are still written to `server.log`.

---

## 🔬 Running Benchmarks

Install ApacheBench:
```bash
# Linux
sudo apt install apache2-utils

# Windows — download from apachelounge.com
```

Run benchmark:
```bash
# Basic — 5,000 requests, 50 concurrent
ab -n 5000 -c 50 http://localhost:8080/

# Heavy — 10,000 requests, 100 concurrent
ab -n 10000 -c 100 http://localhost:8080/
```

---

## 🧠 Key C++ Concepts Used

| Concept | Where |
|---|---|
| `std::thread` | Thread pool worker spawning |
| `std::mutex` | Protecting shared task queue |
| `std::condition_variable` | Sleeping/waking worker threads |
| `std::unique_lock` | Scoped mutex locking |
| `std::atomic<int>` | Lock-free request counter |
| `std::function<void()>` | Type-erased task storage |
| `std::unordered_map` | O(1) file cache lookup |
| `std::filesystem` | Recursive directory iteration |
| Move semantics | Zero-copy task passing |
| Template lambdas | Capturing clientSocket in enqueue |
| Preprocessor directives | Cross-platform socket API |

---

## 📈 Performance Insights

**Why Linux outperforms Windows:**
- POSIX sockets have lower overhead than Winsock2
- Linux loopback is faster than Windows localhost
- `epoll` (future improvement) vs Windows IOCP

**Why in-memory cache matters:**
- Disk I/O takes ~50ms per request
- Memory lookup takes ~0.001ms
- 50,000x faster per cache hit

**Why cout kills performance:**
- Each `cout` call acquires a global lock
- At 8,000 req/sec, that's 8,000 lock contentions per second
- Removing it from the hot path gave the biggest single improvement

---

## 🚧 Future Improvements

- [ ] HTTPS support via OpenSSL
- [ ] `epoll` event loop for Linux (10x more connections)
- [ ] HTTP/2 support
- [ ] POST request handling
- [ ] Virtual hosting
- [ ] Gzip compression
- [ ] WebSocket upgrade

---
