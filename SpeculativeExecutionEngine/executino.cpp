#include <iostream>
#include <future>
#include <vector>
#include <chrono>
#include <thread>
#include <random>
#include <stop_token>

using namespace std::chrono_literals;

int strategy(
    int id,
    int base_delay_ms,
    std::stop_token st
) {
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> jitter(0, 300);

    int total_delay = base_delay_ms + jitter(rng);

    for (int elapsed = 0; elapsed < total_delay; elapsed += 50) {
        if (st.stop_requested()) {
            std::cout << "Strategy " << id << " stopped\n";
            throw std::runtime_error("cancelled");
        }
        std::this_thread::sleep_for(50ms);
    }

    std::cout << "Strategy " << id << " completed\n";
    return id * 10; 
}

int speculative_execute() {
    std::stop_source stopSource;
    std::stop_token token = stopSource.get_token();

    std::vector<std::future<int>> futures;

    futures.push_back(std::async(
        std::launch::async,
        strategy,
        1, 800, token
    ));

    futures.push_back(std::async(
        std::launch::async,
        strategy,
        2, 400, token
    ));

    futures.push_back(std::async(
        std::launch::async,
        strategy,
        3, 1000, token
    ));

    while (true) {
        for (auto& f : futures) {
            if (f.wait_for(0ms) == std::future_status::ready) {
                stopSource.request_stop(); // cancel others
                return f.get();
            }
        }
        std::this_thread::sleep_for(10ms);
    }
}

int main() {
    try {
        int result = speculative_execute();
        std::cout << "Winner result: " << result << "\n";
    } catch (...) {
        std::cout << "All strategies failed\n";
    }
}
