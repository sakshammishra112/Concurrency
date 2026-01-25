#pragma once
#include <string>
#include <functional>
#include <atomic>

class InotifyWatcher {
public:
    explicit InotifyWatcher(const std::string& path);
    ~InotifyWatcher();

    void start(std::function<void(const std::string&)> onEvent);
    void stop();

private:
    int inotifyFd;
    int watchFd;
    std::string watchPath;
    std::atomic<bool> running{false};
};
