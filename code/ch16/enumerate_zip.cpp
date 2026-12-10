// C++23: enumerate (номер + элемент) и zip (идем по двум сразу).
#include <print>
#include <ranges>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> bag{"меч", "зелье", "карта"};
    for (auto [i, name] : std::views::enumerate(bag)) {
        std::println("{}. {}", i + 1, name);
    }

    std::vector<int> prices{40, 15, 60};
    for (auto [name, price] : std::views::zip(bag, prices)) {
        std::println("{:<6} — {}", name, price);
    }
}
