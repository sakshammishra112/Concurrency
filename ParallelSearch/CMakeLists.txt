cmake_minimum_required(VERSION 3.16)
project(FSWatchSearch)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(fs_watch_search
    src/main.cpp
    src/ThreadPool.cpp
    src/FileSearchTask.cpp
    src/InotifyWatcher.cpp
    src/Timeout.cpp
)

target_include_directories(fs_watch_search
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
