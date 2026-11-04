// «Подземелье», глава 12: координаты клетки и смещение — типы-значения с операторами.
#pragma once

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
    bool operator==(const Position&) const = default;
};

inline Position operator+(Position p, Offset d) {
    p += d;
    return p;
}

}  // namespace dungeon
