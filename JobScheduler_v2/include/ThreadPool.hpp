#pragma once
#include "Scheduler.hpp"
#include <vector>
#include <thread>
#include <atomic>

class ThreadPool {
public:
    explicit ThreadPool(size_t workers);
    ~ThreadPool();

    void submit(const Job& job);

private:
    Scheduler scheduler;
    std::vector<std::thread> threads;
    std::atomic<bool> running{true};

    void workerLoop(int id);
};