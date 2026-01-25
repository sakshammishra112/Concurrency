#include "Timeout.hpp"
#include <thread>

void cancelAfterTimeout(std::stop_source src,
                        std::chrono::milliseconds timeout) {
    std::this_thread::sleep_for(timeout);
    src.request_stop();
}
