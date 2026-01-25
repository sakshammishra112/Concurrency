#pragma once
#include <string>
#include <atomic>
#include <stop_token>

class FileSearchTask {
public:
    FileSearchTask(std::string keyword,
                   std::atomic<bool>& found,
                   std::atomic<std::string*>& result);

    void operator()(std::stop_token stoken,
                    const std::string& filePath);

private:
    std::string keyword;
    std::atomic<bool>& found;
    std::atomic<std::string*>& result;
};
