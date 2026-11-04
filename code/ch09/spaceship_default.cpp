// <=> = default: шесть сравнений одной строкой, поле за полем.
#include <compare>
#include <print>

struct Version {
    int major = 0;
    int minor = 0;
    int patch = 0;

    auto operator<=>(const Version&) const = default;   // заодно и == по умолчанию
};

int main() {
    Version game{1, 4, 2};
    Version update{1, 10, 0};

    std::println("1.4.2 <  1.10.0: {}", game < update);    // 4 < 10 — числа, а не строки
    std::println("1.4.2 >= 1.10.0: {}", game >= update);
    std::println("1.4.2 == 1.4.2:  {}", game == Version{1, 4, 2});
    std::println("1.4.2 != 1.4.3:  {}", game != Version{1, 4, 3});

    auto result = game <=> update;                          // сам «космический корабль»
    std::println("game <=> update меньше нуля? {}", result < 0);
}
