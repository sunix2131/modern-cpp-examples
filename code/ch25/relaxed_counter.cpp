// relaxed подходит для счетчика: важна сумма, а не порядок с другими данными.
#include <atomic>
#include <print>
#include <thread>
#include <vector>

int main() {
    std::atomic<long> steps{0};
    {
        std::vector<std::jthread> walkers;
        for (int w = 0; w < 4; ++w) {
            walkers.emplace_back([&steps] {
                for (int i = 0; i < 250'000; ++i) {
                    steps.fetch_add(1, std::memory_order_relaxed);
                }
            });
        }
    }   // join всех потоков — после него итог виден целиком
    std::println("шагов: {}", steps.load());
}

// build: sanitize=thread
