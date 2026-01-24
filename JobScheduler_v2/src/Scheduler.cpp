#include "Scheduler.hpp"

void Scheduler::submit(const Job& job) {
    {
        std::lock_guard lock(mtx);
        queue.push(job);
    }
    cv.notify_one();
}

bool Scheduler::fetch(Job& job) {
    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [&]{
        return stopping || !queue.empty();
    });

    if( stopping && queue.empty() )
        return false;

    job = queue.top();
    queue.pop();
    applyAging(job);
    return true;
}

void Scheduler::shutdown() {
    {
        std::lock_guard<std::mutex> lock(mtx);
        stopping = true;
    }
    cv.notify_all();
}

void Scheduler::applyAging(Job& job) {
    auto now = std::chrono::steady_clock::now();
    auto waitTime = std::chrono::duration_cast<std::chrono::seconds>(
        now - job.created);
    
    if( waitTime.count() > 3 && job.priority != Priority::HIGH) {
        job.priority = static_cast<Priority>(
            static_cast<int>(job.priority) - 1
        );
    }
}