// Бесконечный генератор: награда за каждый следующий уровень подземелья.
#include <generator>
#include <print>
#include <ranges>

std::generator<int> rewards() {
    int gold = 10;
    while (true) {                          // цикл без конца — и это нормально
        co_yield gold;
        gold = gold + gold / 2;             // каждый уровень щедрее в полтора раза
    }
}

int main() {
    for (int gold : rewards() | std::views::take(6)) {   // берем сколько нужно
        std::print("{} ", gold);
    }
    std::println();
}
