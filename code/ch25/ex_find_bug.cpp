// Счётчик атомарный, а шаги теряются.
#include <atomic>
#include <print>
#include <thread>

int main() {
    std::atomic<int> steps{0};
    auto walk = [&steps] {
        for (int i = 0; i < 500'000; ++i) {
            steps.store(steps.load() + 1);
        }
    };
    {
        std::jthread a{walk};
        std::jthread b{walk};
    }
    std::println("шагов: {} (ожидали 1000000)", steps.load());
}

// build: output-varies
