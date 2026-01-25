#include "FileSearchTask.hpp"
#include <fstream>

FileSearchTask::FileSearchTask(std::string k,
                               std::atomic<bool>& f,
                               std::atomic<std::string*>& r)
    : keyword(std::move(k)), found(f), result(r) {}

void FileSearchTask::operator()(std::stop_token stoken,
                                const std::string& filePath) {
    if (stoken.stop_requested() || found.load())
        return;

    std::ifstream file(filePath);
    if (!file)
        return;

    std::string line;
    while (std::getline(file, line)) {
        if (stoken.stop_requested() || found.load())
            return;

        if (line.find(keyword) != std::string::npos) {
            bool expected = false;
            if (found.compare_exchange_strong(expected, true)) {
                result.store(new std::string(filePath));
            }
            return;
        }
    }
}
