// Фабрики: iota считает сам, repeat повторяет; бесконечность + take.
#include <print>
#include <ranges>

int main() {
    for (int level : std::views::iota(1, 6)) {                   // 1, 2, 3, 4, 5
        std::print("{} ", level);
    }
    std::println();

    auto squares = std::views::iota(1)                           // 1, 2, 3, … без конца
        | std::views::transform([](int n) { return n * n; })
        | std::views::filter([](int n) { return n % 2 == 1; })
        | std::views::take(4);                                   // бесконечность укрощена
    for (int s : squares) {
        std::print("{} ", s);
    }
    std::println();

    for (char c : std::views::repeat('*', 5)) {                 // C++23
        std::print("{}", c);
    }
    std::println();
}
