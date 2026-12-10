// Сокращенная запись: концепт перед auto в параметре (C++20).
#include <concepts>
#include <print>
#include <ranges>
#include <string>
#include <vector>

void heal(std::integral auto& hp, std::integral auto amount) {    // два независимых целых типа
    hp = hp + amount;
}

auto sum_all(const std::ranges::range auto& values) {            // все, по чему можно пройти
    std::ranges::range_value_t<decltype(values)> total{};
    for (const auto& v : values) {
        total = total + v;
    }
    return total;
}

int main() {
    int hp = 5;
    heal(hp, 3);
    long long big = 1'000'000'000'000;
    heal(big, 1);
    std::println("{} {}", hp, big);
    std::println("{} {}", sum_all(std::vector{1, 2, 3}), sum_all(std::vector<std::string>{"а", "б"}));
}
