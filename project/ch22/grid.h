// «Подземелье», глава 22: сетка для чего угодно — шаблон класса.
#pragma once

#include "position.h"

#include <concepts>
#include <vector>

namespace dungeon {

template <std::copyable T>                 // клетку нужно уметь копировать (fill)
class Grid {
public:
    Grid() = default;                                      // пустая сетка 0 × 0
    Grid(int width, int height, const T& fill)
        : width_{width}, height_{height}, cells_(static_cast<std::size_t>(width * height), fill) {}

    int width() const { return width_; }
    int height() const { return height_; }
    bool inside(Position p) const { return p.x >= 0 && p.x < width_ && p.y >= 0 && p.y < height_; }

    T& at(Position p) { return cells_[index(p)]; }
    const T& at(Position p) const { return cells_[index(p)]; }

private:
    std::size_t index(Position p) const { return static_cast<std::size_t>(p.y * width_ + p.x); }

    int width_ = 0;
    int height_ = 0;
    std::vector<T> cells_;     // не годится для T = bool: vector<bool> не отдаёт bool& (см. главу)
};

}  // namespace dungeon
