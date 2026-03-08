#pragma once
#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>

class ThreadPool {
public:
    // Create pool with N worker threads
    ThreadPool(int numThreads);

    // Destructor — gracefully stop all threads
    ~ThreadPool();

    // Push a new task into the queue
    // std::function<void()> = any callable (lambda, function pointer)
    void enqueue(std::function<void()> task);

private:
    // The actual worker threads
    std::vector<std::thread> workers;

    // Shared task queue — all workers pull from this
    std::queue<std::function<void()>> taskQueue;

    // Protects taskQueue from simultaneous access
    std::mutex queueMutex;

    // Workers sleep on this when queue is empty
    std::condition_variable condition;

    // Flag to tell workers to stop
    bool stop = false;

    // The function each worker thread runs
    void workerLoop();
};