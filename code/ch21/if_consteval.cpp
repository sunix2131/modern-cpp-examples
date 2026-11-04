// if consteval (C++23): узнать, считаемся ли мы сейчас при компиляции.
#include <print>

constexpr int roll(int sides) {
    if consteval {
        return sides / 2;                     // при компиляции — «средний» бросок
    } else {
        return sides;                         // при запуске — тут мог бы быть настоящий генератор
    }
}

int main() {
    constexpr int at_compile = roll(20);
    int sides = 20;
    int at_run = roll(sides);
    std::println("при компиляции {}, при запуске {}", at_compile, at_run);
}
