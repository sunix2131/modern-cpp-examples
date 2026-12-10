// Цикл compare_exchange: атомарно обновить рекорд — «если мой удар сильнее».
#include <atomic>
#include <print>
#include <thread>
#include <vector>

void update_record(std::atomic<int>& record, int hit) {
    int current = record.load();
    while (hit > current && !record.compare_exchange_weak(current, hit)) {
        // не вышло: кто-то успел раньше; current уже обновлен — проверяем снова
    }
}

int main() {
    std::atomic<int> record{0};
    {
        std::vector<std::jthread> heroes;
        for (int h = 1; h <= 4; ++h) {
            heroes.emplace_back([&record, h] {
                for (int i = 0; i < 10'000; ++i) {
                    update_record(record, (i * 7 + h * 13) % 1000);
                }
            });
        }
    }
    std::println("сильнейший удар: {}", record.load());
}

// build: sanitize=thread
