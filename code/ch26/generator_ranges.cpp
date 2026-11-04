// Генератор — это range: к нему цепляются views и ranges::to.
#include <generator>
#include <print>
#include <random>
#include <ranges>
#include <vector>

std::generator<int> dice_rolls(unsigned seed) {
    std::mt19937 gen{seed};                 // mt19937 одинаков во всех библиотеках
    while (true) {
        co_yield static_cast<int>(gen() % 6) + 1;
    }
}

int main() {
    std::vector<int> crits = dice_rolls(7)
                           | std::views::filter([](int d) { return d >= 5; })   // только 5 и 6
                           | std::views::take(5)
                           | std::ranges::to<std::vector>();
    std::println("крит-броски: {}", crits);
}
