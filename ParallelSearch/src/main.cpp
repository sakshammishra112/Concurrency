#include <ParallelSearch/ThreadPool.hpp>
#include "FileSearchTask.hpp"
#include "InotifyWatcher.hpp"

#include <filesystem>
#include <atomic>
#include <iostream>

int main() {
    std::atomic<bool> found(false);
    std::atomic<std::string*> result(nullptr);

    ThreadPool pool(4);
    FileSearchTask searchTask("TODO", found, result);

    InotifyWatcher watcher("../test_data");

    watcher.start([&](const std::string& filePath) {
        pool.submit([&, filePath](std::stop_token stoken) {
            searchTask(stoken, filePath);
        });
    });

    std::cout << "Watching directory... (Ctrl+C to exit)\n";

    while (!found) {
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    if (result.load()) {
        std::cout << "Keyword found in: "
                  << *result.load() << "\n";
    }

    watcher.stop();
}