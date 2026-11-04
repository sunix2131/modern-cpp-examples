// Одно действие fetch_add вместо двух.
#include <atomic>
#include <print>
#include <thread>

int main() {
    std::atomic<int> steps{0};
    auto walk = [&steps] {
        for (int i = 0; i < 500'000; ++i) {
            steps.fetch_add(1);             // или ++steps — тоже одно действие
        }
    };
    {
        std::jthread a{walk};
        std::jthread b{walk};
    }
    std::println("шагов: {}", steps.load());
}

// build: sanitize=thread
