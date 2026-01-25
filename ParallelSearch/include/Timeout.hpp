#pragma once
#include <stop_token>
#include <chrono>

void cancelAfterTimeout(std::stop_source src,
                        std::chrono::milliseconds timeout);
