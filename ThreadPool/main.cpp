#include <iostream>
#include "thread_pool.hpp"

int slow_add(int a, int b) {
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    return a + b;
}

int main() {
    ThreadPool pool(4);

    auto f1 = pool.submit(slow_add, 2, 3);
    auto f2 = pool.submit(slow_add, 10, 20);
    auto f3 = pool.submit([] {
        return std::string("Hello from pool");
    });

    std::cout << f1.get() << "\n";
    std::cout << f2.get() << "\n";
    std::cout << f3.get() << "\n";
}