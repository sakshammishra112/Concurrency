#pragma once
#include <chrono>

enum class Priority {
    HIGH = 0,
    MEDIUM = 1,
    LOW = 2
};

struct Job {
    int id;
    Priority priority;
    std::chrono::steady_clock::time_point deadline;
    std::chrono::steady_clock::time_point created;

    bool operator>(const Job& other) const {
        return this->deadline > other.deadline;
    }
};