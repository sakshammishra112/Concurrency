#pragma once

#include <fstream>
#include <mutex>
#include <string>

class ThreadSafeLogger {
public:
    explicit ThreadSafeLogger(const std::string& filename);

    ThreadSafeLogger(const ThreadSafeLogger&) = delete;
    ThreadSafeLogger& operator=(const ThreadSafeLogger&) = delete;

    void log(const std::string& message);

private:
    std::ofstream file_;
    std::mutex mutex_;

    std::string current_timestamp() const;
};