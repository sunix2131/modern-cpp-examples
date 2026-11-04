// Стандартные концепты: требования к типу записаны прямо в шаблоне.
#include <concepts>
#include <memory>
#include <print>
#include <string>
#include <vector>

template <std::integral T>                 // только целые: int, long, char, bool…
T half(T value) {
    return value / 2;
}

template <std::floating_point T>           // только дробные: float, double…
T half(T value) {
    return value / 2;
}

int main() {
    std::println("{} {}", half(7), half(7.0));

    static_assert(std::integral<int>);                       // проверки при компиляции
    static_assert(!std::integral<double>);
    static_assert(std::totally_ordered<std::string>);         // <, >, <=, >=, ==, != есть
    static_assert(std::copyable<std::vector<int>>);
    static_assert(!std::copyable<std::unique_ptr<int>>);
    std::println("все проверки прошли при компиляции");
}
