// auto: тип берётся из того, чем инициализируем.
#include <print>
#include <type_traits>

int main() {
    auto lives = 3;        // int
    auto gold = 3'000'000'000LL;  // long long: суффикс LL
    auto speed = 1.5;      // double
    auto ratio = 1.5f;     // float
    auto letter = 'K';     // char
    auto ok = true;        // bool

    // static_assert — проверка во время компиляции: не сошлось — ошибка сборки.
    static_assert(std::is_same_v<decltype(lives), int>);
    static_assert(std::is_same_v<decltype(gold), long long>);
    static_assert(std::is_same_v<decltype(speed), double>);
    static_assert(std::is_same_v<decltype(ratio), float>);
    static_assert(std::is_same_v<decltype(letter), char>);
    static_assert(std::is_same_v<decltype(ok), bool>);

    std::println("{} {} {} {} {} {}", lives, gold, speed, ratio, letter, ok);
}
