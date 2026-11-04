// Fold-выражения (C++17): свернуть пакет одним оператором.
#include <print>
#include <string>

template <typename... Ts>
auto sum(const Ts&... values) {
    return (... + values);                   // ((a + b) + c) + d — левая свёртка
}

template <typename... Ts>
bool all_alive(const Ts&... hp) {
    return ((hp > 0) && ...);                // каждый > 0
}

template <typename... Ts>
auto total_with_start(const Ts&... values) {
    return (0 + ... + values);               // с начальным значением: пустой пакет даст 0
}

int main() {
    std::println("{}", sum(1, 2, 3, 4));
    std::println("{}", sum(std::string{"огне"}, "нный ", "шар"));
    std::println("{} {}", all_alive(5, 3, 1), all_alive(5, 0, 1));
    std::println("{} {}", total_with_start(), total_with_start(10, 20));
}
