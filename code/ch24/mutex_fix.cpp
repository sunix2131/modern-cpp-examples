// Мьютекс — ключ от комнаты: внутри может быть только один поток.
#include <mutex>
#include <print>
#include <thread>

int main() {
    int gold = 0;
    std::mutex gold_mutex;                  // защищает gold
    auto collect = [&] {
        for (int i = 0; i < 1'000'000; ++i) {
            std::lock_guard lock{gold_mutex};   // взял ключ...
            ++gold;
        }                                       // ...отдал ключ (деструктор lock_guard)
    };
    {
        std::jthread a{collect};
        std::jthread b{collect};
    }
    std::println("золото: {}", gold);
}

// build: sanitize=thread
