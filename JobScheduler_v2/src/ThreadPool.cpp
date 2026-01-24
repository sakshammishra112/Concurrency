#include "ThreadPool.hpp"
#include <iostream>

ThreadPool::ThreadPool(size_t workers) {
    for( size_t i = 0; i < workers; i++ ) {
        threads.emplace_back(&ThreadPool::workerLoop, this, i);
    }
}

ThreadPool::~ThreadPool() {
    running = false;
    scheduler.shutdown();
    for( auto& t : threads )
        t.join();
}

void ThreadPool::submit(const Job& job) {
    scheduler.submit(job);
}

void ThreadPool::workerLoop(int id) {
    Job job;
    while( running && scheduler.fetch(job) ) {
        std::cout << "[Worker " << id << "] Executing Job "
                  << job.id << " | Deadline in "
                  << std::chrono::duration_cast<std::chrono::milliseconds>(
                    job.deadline - std::chrono::steady_clock::now()
                  ).count()
                  << " ms\n";
                
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}