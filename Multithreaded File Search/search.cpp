#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <thread>
#include <mutex>
#include <atomic>
#include <stop_token>
#include <filesystem>
#include <algorithm>

namespace fs = std::filesystem;

std::mutex cout_mutex;
std::atomic<bool> found{false};

/**
 * Worker function: searches keyword in assigned files
 */
void search_files(std::stop_token st,
                  const std::vector<fs::path>& files,
                  const std::string& keyword)
{
    for (const auto& file : files) {

        if (st.stop_requested() || found.load(std::memory_order_relaxed))
            return;

        std::ifstream in(file);
        if (!in.is_open())
            continue;

        std::string line;
        size_t line_number = 0;

        while (std::getline(in, line)) {
            ++line_number;

            if (st.stop_requested() || found.load(std::memory_order_relaxed))
                return;

            if (line.find(keyword) != std::string::npos) {
                found.store(true, std::memory_order_relaxed);

                std::lock_guard<std::mutex> lock(cout_mutex);
                std::cout << "FOUND in file: " << file
                          << " (line " << line_number << ")\n";
                return;
            }
        }
    }
}

/**
 * Collects all regular files recursively from a directory
 */
std::vector<fs::path> collect_files(const fs::path& root)
{
    std::vector<fs::path> files;

    for (const auto& entry : fs::recursive_directory_iterator(root)) {
        if (entry.is_regular_file()) {
            files.push_back(entry.path());
        }
    }
    return files;
}

int main(int argc, char* argv[])
{
    if (argc < 3) {
        std::cerr << "Usage: ./search <directory> <keyword>\n";
        return 1;
    }

    fs::path root = argv[1];
    std::string keyword = argv[2];

    if (!fs::exists(root)) {
        std::cerr << "Directory does not exist\n";
        return 1;
    }

    auto files = collect_files(root);

    if (files.empty()) {
        std::cerr << "No files to search\n";
        return 1;
    }

    const unsigned int thread_count =
        std::max(1u, std::thread::hardware_concurrency());

    const size_t chunk_size = (files.size() + thread_count - 1) / thread_count;

    std::stop_source stop_source;
    std::vector<std::jthread> workers;

    for (unsigned int i = 0; i < thread_count; ++i) {
        size_t begin = i * chunk_size;
        size_t end = std::min(begin + chunk_size, files.size());

        if (begin >= end)
            break;

        std::vector<fs::path> chunk(files.begin() + begin,
                                    files.begin() + end);

        workers.emplace_back(
            search_files,
            stop_source.get_token(),
            std::move(chunk),
            keyword
        );
    }

    // Wait until found OR all threads finish
    for (auto& t : workers) {
        if (found.load()) {
            stop_source.request_stop();
            break;
        }
    }

    // jthread auto-joins here

    if (!found.load()) {
        std::cout << "Keyword not found\n";
    }

    return 0;
}
