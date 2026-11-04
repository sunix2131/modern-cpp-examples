// Ловушка: замок без имени — временный объект, он отпускает мьютекс сразу же.
#include <mutex>
#include <print>
#include <thread>

int main() {
    int gold = 0;
    std::mutex gold_mutex;                  // защищает gold
    auto collect = [&] {
        for (int i = 0; i < 1'000'000; ++i) {
            std::lock_guard{gold_mutex};        // без имени: взял и тут же отдал
            ++gold;
        }
    };
    {
        std::jthread a{collect};
        std::jthread b{collect};
    }
    std::println("золото: {}", gold);
}

// build: expect-sanitizer=thread:data_race
