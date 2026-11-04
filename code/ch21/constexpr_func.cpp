// constexpr-функция: может работать и при компиляции, и при запуске.
#include <array>
#include <iostream>
#include <print>

constexpr int xp_for_level(int level) {                  // опыт, нужный для уровня
    int xp = 0;
    for (int l = 1; l < level; ++l) {
        xp = xp + l * 100;
    }
    return xp;
}

constexpr std::array<int, 6> make_table() {              // целая таблица — заранее
    std::array<int, 6> table{};
    for (int level = 1; level <= 6; ++level) {
        table[static_cast<std::size_t>(level - 1)] = xp_for_level(level);
    }
    return table;
}

constexpr auto xp_table = make_table();                  // вычислено при компиляции

static_assert(xp_for_level(3) == 300);                    // проверено при компиляции
static_assert(xp_table[5] == 1500);

int main() {
    for (int xp : xp_table) {
        std::print("{} ", xp);
    }
    std::println();

    int level = 0;
    std::cin >> level;                                    // значение известно только при запуске
    std::println("для уровня {} нужно {} опыта", level, xp_for_level(level));   // та же функция
}

// build: stdin=level.input
