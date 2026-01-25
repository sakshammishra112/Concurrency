#include <ParallelSearch/ThreadPool.hpp>

ThreadPool::ThreadPool(size_t size) {
    for( size_t i = 0; i < size; ++i ) {
        workers.emplace_back([this](std::stop_token stoken){
            workerLoop(stoken);
        });
    }
}

ThreadPool::~ThreadPool() {
    shutdown();
}

void ThreadPool::submit(std::function<void(std::stop_token)> task) {
    {
        std::lock_guard<std::mutex> lock(mtx);
        tasks.push(task);
    }
    cv.notify_one();
}

void ThreadPool::shutdown() {
    {
        std::lock_guard<std::mutex> lock(mtx);
        stopping = true;
    }
    cv.notify_all();
}

void ThreadPool::workerLoop(std::stop_token stoken) {
    while( !stoken.stop_requested() ) {
        std::function<void(std::stop_token)> task;

        {
            std::unique_lock<std::mutex> lock(mtx);
            cv.wait(lock, [&] {
                return stopping || !tasks.empty();
            });

            if( stopping || tasks.empty() )
                return;

            task = std::move(tasks.front());
            tasks.pop();
        }
        task(stoken);
    }
}