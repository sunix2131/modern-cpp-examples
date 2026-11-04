// «Подземелье», глава 11: карта уровня и виды клеток.
#pragma once

#include "position.h"

#include <array>
#include <string_view>

namespace dungeon {

enum class Cell { Wall, Floor, Chest, Exit };   // 'g' на карте — место появления монстра

using LevelRows = std::array<std::string_view, 5>;

// Первый уровень (с проломом в правой стене второй строки).
inline constexpr LevelRows first_level = {
    "#########",
    "#   .  $#",
    "#  ###  ",
    "#  g   >#",
    "#########",
};

// Карта. Инвариант: всё за пределами строк считается стеной.
class Level {
public:
    explicit Level(const LevelRows& rows) : rows_{rows} {}

    Cell cell(Position p) const;
    char symbol(Position p) const;      // символ для рисования
    int height() const { return static_cast<int>(rows_.size()); }
    int width(int y) const;

private:
    bool is_inside(Position p) const;

    LevelRows rows_;
};

}  // namespace dungeon
