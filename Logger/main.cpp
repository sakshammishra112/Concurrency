#include "ThreadSafeLogger.h"
#include <thread>
#include <vector>

void worker(ThreadSafeLogger& logger, int id) {
    for (int i = 0; i < 5; ++i) {
        logger.log("Worker " + std::to_string(id) +
                   " logging message " + std::to_string(i));
    }
}

int main() {
    ThreadSafeLogger logger("app.log");

    std::vector<std::thread> threads;
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back(worker, std::ref(logger), i);
    }

    for (auto& t : threads) {
        t.join();
    }
}
