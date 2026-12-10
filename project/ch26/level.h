// «Подземелье», глава 26: карта уровня и виды клеток.
#pragma once

#include "position.h"

#include <array>
#include <string_view>

namespace dungeon {

enum class Cell { Wall, Floor, Chest, Exit };   // 'g', 'r' — места появления монстров

using LevelRows = std::array<std::string_view, 5>;

// Первый уровень (с проломом в правой стене второй строки).
inline constexpr LevelRows first_level = {
    "#########",
    "#   r! $#",
    "#  ###  ",
    "#  g   >#",
    "#########",
};

inline constexpr Position hero_start{1, 1};

// Карта. Инвариант: все за пределами строк считается стеной.
class Level {
public:
    explicit Level(const LevelRows& rows) : rows_{rows} {}

    Cell cell(Position p) const;
    char symbol(Position p) const;      // символ для рисования
    int height() const { return static_cast<int>(rows_.size()); }
    int width(int y) const;
    int max_width() const;              // ширина самой длинной строки

private:
    bool is_inside(Position p) const;

    LevelRows rows_;
};

}  // namespace dungeon
