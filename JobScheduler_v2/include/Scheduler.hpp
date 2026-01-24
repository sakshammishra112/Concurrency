#pragma once
#include "Job.hpp"
#include <queue>
#include <mutex>
#include <condition_variable>

class Scheduler {
public:
    void submit(const Job& job);
    bool fetch(Job& job);
    void shutdown();
private:
    std::priority_queue<Job, std::vector<Job>, std::greater<>> queue;
    std::mutex mtx;
    std::condition_variable cv;
    bool stopping = false;

    void applyAging(Job& job);
};

