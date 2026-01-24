#include "ThreadPool.hpp"
#include <chrono>

int main() {
    ThreadPool pool(3);

    auto now = std::chrono::steady_clock::now();

    pool.submit({1, Priority::LOW, now + std::chrono::seconds(5), now});
    pool.submit({2, Priority::HIGH, now + std::chrono::seconds(2), now});
    pool.submit({3, Priority::MEDIUM, now + std::chrono::seconds(4), now});
    pool.submit({4, Priority::LOW, now + std::chrono::seconds(1), now});

    std::this_thread::sleep_for(std::chrono::seconds(6));
}
