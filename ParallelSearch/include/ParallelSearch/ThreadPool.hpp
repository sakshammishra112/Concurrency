#pragma once
#include <vector>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <stop_token>
#include <thread>

class ThreadPool {
public:
    explicit ThreadPool(size_t size);
    ~ThreadPool();

    void submit(std::function<void(std::stop_token)> task);
    void shutdown();
private:
    std::vector<std::jthread> workers;
    std::queue<std::function<void(std::stop_token)>> tasks;

    std::mutex mtx;
    std::condition_variable cv;
    bool stopping = false;

    void workerLoop(std::stop_token stoken);
};
