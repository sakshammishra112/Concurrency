#include <iostream>
#include <future>
#include <thread>
#include <vector>
#include <chrono>
#include <string>

// Fake Image Type

struct Image {
    std::string name;
    std::vector<int> pixels;
};

// Stage 1: Load Image

std::future<Image> load_image_async(const std::string& filename) {
    return std::async(std::launch::async, [filename] {
        std::cout << "[Load] Loading image: " << filename << "\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(500));

        Image img;
        img.name = filename;
        img.pixels = {1, 2, 3, 4, 5};  // dummy pixel data

        return img;
    });
}

// Stage 2: Process Image

std::future<Image> process_image_async(std::future<Image> input_future) {
    return std::async(std::launch::async, [f = std::move(input_future)]() mutable {
        Image img = f.get();  // waits for load stage
        std::cout << "[Process] Processing image: " << img.name << "\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(700));

        for (auto& pixel : img.pixels) {
            pixel *= 2;  // simple "filter"
        }

        return img;
    });
}

// Stage 3: Save Image

std::future<void> save_image_async(std::future<Image> input_future) {
    return std::async(std::launch::async, [f = std::move(input_future)]() mutable {
        Image img = f.get();  // waits for processing
        std::cout << "[Save] Saving image: " << img.name << "\n";
        std::this_thread::sleep_for(std::chrono::milliseconds(400));

        std::cout << "[Save] Image saved with pixels: ";
        for (int p : img.pixels) {
            std::cout << p << " ";
        }
        std::cout << "\n";
    });
}

// Main Pipeline

int main() {
    std::cout << "Starting image processing pipeline...\n";

    auto loaded   = load_image_async("photo.png");
    auto processed = process_image_async(std::move(loaded));
    auto saved    = save_image_async(std::move(processed));

    saved.get();  // wait for pipeline completion

    std::cout << "Pipeline finished successfully.\n";
    return 0;
}
