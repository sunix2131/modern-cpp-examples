// «Подземелье», глава 27: координаты клетки и смещение — типы-значения с операторами.
#pragma once

#include <compare>
#include <format>
#include <string>

namespace dungeon {

struct Offset {
    int dx = 0;
    int dy = 0;
};

struct Position {
    int x = 0;
    int y = 0;

    constexpr Position& operator+=(Offset d) {
        x = x + d.dx;
        y = y + d.dy;
        return *this;
    }
    auto operator<=>(const Position&) const = default;   // порядок нужен для std::map и flat_map
};

constexpr Position operator+(Position p, Offset d) {
    p += d;
    return p;
}

}  // namespace dungeon

// std::format и std::println печатают Position как «(x, y)».
template <>
struct std::formatter<dungeon::Position> : std::formatter<std::string> {
    auto format(dungeon::Position p, std::format_context& ctx) const {
        return std::formatter<std::string>::format(std::format("({}, {})", p.x, p.y), ctx);
    }
};
