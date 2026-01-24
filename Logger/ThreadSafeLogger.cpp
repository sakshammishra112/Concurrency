#include "ThreadSafeLogger.hpp"
#include <chrono>
#include <iomanip>
#include <sstream>
#include <stdexcept>

ThreadSafeLogger::ThreadSafeLogger(const std::string& filename)
    : file_(filename, std::ios::app)
{
    if (!file_) {
        throw std::runtime_error("Failed to open log file");
    }
}

void ThreadSafeLogger::log(const std::string& message) {
    // 1. Format message OUTSIDE lock (reduce contention)
    std::ostringstream formatted;
    formatted << "[" << current_timestamp() << "] "
              << message << '\n';

    // 2️. Lock only for I/O
    {
        std::scoped_lock lock(mutex_);
        file_ << formatted.str();
        file_.flush();
    }
}

std::string ThreadSafeLogger::current_timestamp() const {
    using namespace std::chrono;

    auto now = system_clock::now();
    auto time = system_clock::to_time_t(now);
    auto ms = duration_cast<milliseconds>(
        now.time_since_epoch()) % 1000;

    std::tm tm{};
#ifdef _WIN32
    localtime_s(&tm, &time);
#else
    localtime_r(&time, &tm);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S")
        << "." << std::setw(3) << std::setfill('0') << ms.count();

    return oss.str();
}
