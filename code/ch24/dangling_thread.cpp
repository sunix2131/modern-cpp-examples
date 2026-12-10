// Ловушка: поток пережил переменную, которую захватил по ссылке.
#include <chrono>
#include <print>
#include <string>
#include <thread>
#include <vector>

using namespace std::chrono_literals;

std::jthread start_counting() {
    std::vector<int> loot{5, 10, 20};       // локальная — умрет при выходе из функции
    return std::jthread{[&loot] {           // захват по ссылке
        std::this_thread::sleep_for(50ms);
        int sum = 0;
        for (int x : loot) {                // loot уже уничтожен
            sum += x;
        }
        std::println("добыча: {}", sum);
    }};
}

int main() {
    std::jthread counter = start_counting();
    std::println("main: считаем в фоне");
}

// build: expect-sanitizer=address:stack-use-after-return
