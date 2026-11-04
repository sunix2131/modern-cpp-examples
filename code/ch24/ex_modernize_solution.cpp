// Ни lock(), ни detach(), ни sleep_for.
#include <mutex>
#include <print>
#include <thread>

int main() {
    std::mutex m;
    int hits = 0;                           // защищено m
    auto worker = [&] {
        for (int i = 0; i < 1000; ++i) {
            std::lock_guard lock{m};
            ++hits;
        }
    };
    {
        std::jthread a{worker};
        std::jthread b{worker};
    }                                       // оба потока точно закончили
    std::println("{}", hits);               // 2000, всегда
}

// build: sanitize=thread
