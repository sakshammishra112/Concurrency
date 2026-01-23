#ifndef TASK_HPP
#define TASK_HPP

#include <future>
#include <chrono>
#include <type_traits>
#include <utility>

template <typename T>
class Task {
    std::future<T> future_;

public:
    explicit Task(std::future<T>&& f)
        : future_(std::move(f)) {}

    bool ready_for(std::chrono::milliseconds timeout) {
        return future_.wait_for(timeout)
               == std::future_status::ready;
    }

    T get() {
        return future_.get();
    }
};

// Factory function
template <typename F, typename... Args>
auto make_task(std::launch policy, F&& f, Args&&... args) {
    using ReturnType =
        std::invoke_result_t<F, Args...>;

    return Task<ReturnType>(
        std::async(
            policy,
            std::forward<F>(f),
            std::forward<Args>(args)...
        )
    );
}

#endif 
