#include "threadpool.h"
#include <iostream>

// Constructor: spawn N worker threads 
ThreadPool::ThreadPool(int numThreads) {
    std::cout << "✔ Thread pool started with "
              << numThreads << " workers\n";

    for (int i = 0; i < numThreads; i++) {
        // Each worker runs workerLoop() forever until stop=true
        workers.emplace_back(&ThreadPool::workerLoop, this);
    }
}

// Destructor: cleanly shut down all threads 
ThreadPool::~ThreadPool() {
    {
        // Lock the mutex, set stop flag
        std::unique_lock<std::mutex> lock(queueMutex);
        stop = true;
    }

    // Wake ALL sleeping workers so they can see stop=true and exit
    condition.notify_all();

    // Wait for every worker thread to finish
    for (auto& worker : workers) {
        if (worker.joinable())
            worker.join();
    }

    std::cout << "✔ Thread pool shut down\n";
}

// enqueue: push a task into the queue
void ThreadPool::enqueue(std::function<void()> task) {
    {
        std::unique_lock<std::mutex> lock(queueMutex);
        taskQueue.push(std::move(task));
    }
    // Wake ONE sleeping worker to handle this task
    condition.notify_one();
}

// workerLoop: what each thread does forever
void ThreadPool::workerLoop() {
    while (true) {
        std::function<void()> task;

        {
            std::unique_lock<std::mutex> lock(queueMutex);

            // Sleep here until: queue has work OR stop is true
            // This is the key line — avoids busy waiting
            condition.wait(lock, [this] {
                return !taskQueue.empty() || stop;
            });

            // If stopping and no work left, exit the thread
            if (stop && taskQueue.empty()) return;

            // Grab the next task from the front of the queue
            task = std::move(taskQueue.front());
            taskQueue.pop();
        }
        // ← mutex is released HERE before running the task
        //   so other workers can grab their own tasks simultaneously

        // Run the task (handle the client)
        task();
    }
}