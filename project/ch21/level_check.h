// «Подземелье», глава 21: правила карты, проверяемые при компиляции.
#pragma once

#include "level.h"

namespace dungeon {

// Сколько раз символ встречается на карте.
constexpr int count_symbol(const LevelRows& rows, char symbol) {
    int n = 0;
    for (std::string_view row : rows) {
        for (char c : row) {
            n = n + (c == symbol ? 1 : 0);
        }
    }
    return n;
}

// Символ в клетке; за краем — стена (тот же инвариант, что у Level).
constexpr char symbol_at(const LevelRows& rows, Position p) {
    if (p.y < 0 || p.y >= static_cast<int>(rows.size())) {
        return '#';
    }
    std::string_view row = rows[static_cast<std::size_t>(p.y)];
    return p.x >= 0 && p.x < static_cast<int>(row.size()) ? row[static_cast<std::size_t>(p.x)] : '#';
}

// Верхняя и нижняя строки — сплошная стена.
constexpr bool closed_top_and_bottom(const LevelRows& rows) {
    for (std::string_view row : {rows.front(), rows.back()}) {
        for (char c : row) {
            if (c != '#') {
                return false;
            }
        }
    }
    return true;
}

static_assert(count_symbol(first_level, '>') == 1, "на уровне ровно один выход");
static_assert(count_symbol(first_level, '$') == 1, "на уровне ровно один сундук");
static_assert(symbol_at(first_level, hero_start) == ' ', "герой начинает на свободной клетке");
static_assert(closed_top_and_bottom(first_level), "верх и низ карты — стена");
static_assert(count_symbol(first_level, 'g') + count_symbol(first_level, 'r') >= 1,
              "без монстров скучно");

}  // namespace dungeon
