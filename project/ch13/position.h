// «Подземелье», глава 13: координаты клетки и смещение — типы-значения с операторами.
#pragma once

#include <compare>

namespace dungeon {

struct Offset {
    int dx = 0;
    int dy = 0;
};

struct Position {
    int x = 0;
    int y = 0;

    Position& operator+=(Offset d) {
        x = x + d.dx;
        y = y + d.dy;
        return *this;
    }
    auto operator<=>(const Position&) const = default;   // порядок нужен для std::map
};

inline Position operator+(Position p, Offset d) {
    p += d;
    return p;
}

}  // namespace dungeon
