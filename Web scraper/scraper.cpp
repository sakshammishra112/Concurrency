#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <semaphore>

#include <curl/curl.h>

#include "task.hpp"

using namespace std::chrono_literals;

// Data Model

struct PageResult {
    std::string url;
    std::string content;
};

// Concurrency Limit

std::counting_semaphore<4> semaphore(4);

// curl write callback

size_t write_callback(void* data, size_t size, size_t nmemb, void* userp) {
    std::string* buffer = static_cast<std::string*>(userp);
    buffer->append(static_cast<char*>(data), size * nmemb);
    return size * nmemb;
}

// REAL Network Fetch (sync by design)

PageResult fetch_url(const std::string& url) {
    semaphore.acquire();   // back-pressure

    CURL* curl = curl_easy_init();
    if (!curl) {
        semaphore.release();
        throw std::runtime_error("Failed to init curl");
    }

    std::string response;

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L); // network timeout

    CURLcode res = curl_easy_perform(curl);

    curl_easy_cleanup(curl);
    semaphore.release();

    if (res != CURLE_OK) {
        throw std::runtime_error(
            std::string("curl error: ") + curl_easy_strerror(res)
        );
    }

    return { url, response };
}

// Deferred Parsing

std::string parse_html(const std::string& content) {
    return "Parsed(" + std::to_string(content.size()) + " bytes)";
}

int main() {

    // curl must be initialized ONCE
    curl_global_init(CURL_GLOBAL_ALL);

    std::vector<std::string> urls = {
        "https://google.com",
        "https://openai.com",
        "https://github.com",
        "https://cplusplus.com"
    };

    std::vector<Task<PageResult>> tasks;

    for (const auto& url : urls) {
        tasks.push_back(
            make_task(
                std::launch::async,
                fetch_url,
                url
            )
        );
    }

    for (auto& task : tasks) {
        if (task.ready_for(5s)) {
            try {
                PageResult page = task.get();

                auto parse_task = make_task(
                    std::launch::deferred,
                    parse_html,
                    page.content
                );

                std::cout << "Fetched: " << page.url
                          << " | size = "
                          << page.content.size()
                          << " bytes\n";

                std::cout << parse_task.get() << "\n";
            } catch (const std::exception& e) {
                std::cout << "Error: " << e.what() << "\n";
            }
        } else {
            std::cout << "Timeout while fetching\n";
        }
    }

    curl_global_cleanup();
    return 0;
}
