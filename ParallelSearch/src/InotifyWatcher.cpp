#include "InotifyWatcher.hpp"
#include <sys/inotify.h>
#include <unistd.h>
#include <limits.h>
#include <cstring>
#include <thread>
#include <iostream>

InotifyWatcher::InotifyWatcher(const std::string& path)
    : watchPath(path) {

    inotifyFd = inotify_init1(IN_NONBLOCK);
    if (inotifyFd < 0)
        throw std::runtime_error("inotify_init failed");

    watchFd = inotify_add_watch(
        inotifyFd,
        watchPath.c_str(),
        IN_CREATE | IN_MODIFY
    );

    if (watchFd < 0)
        throw std::runtime_error("inotify_add_watch failed");
}

InotifyWatcher::~InotifyWatcher() {
    stop();
    close(inotifyFd);
}

void InotifyWatcher::start(
    std::function<void(const std::string&)> onEvent) {

    running = true;

    std::thread([this, onEvent] {
        char buffer[4096]
            __attribute__((aligned(__alignof__(struct inotify_event))));

        while (running) {
            ssize_t length = read(inotifyFd, buffer, sizeof(buffer));
            if (length <= 0) {
                std::this_thread::sleep_for(std::chrono::milliseconds(50));
                continue;
            }

            for (char* ptr = buffer; ptr < buffer + length; ) {
                auto* event = reinterpret_cast<inotify_event*>(ptr);

                if (event->len > 0 &&
                    (event->mask & (IN_CREATE | IN_MODIFY))) {

                    std::string fullPath =
                        watchPath + "/" + event->name;

                    onEvent(fullPath);
                }

                ptr += sizeof(inotify_event) + event->len;
            }
        }
    }).detach();
}

void InotifyWatcher::stop() {
    running = false;
}
