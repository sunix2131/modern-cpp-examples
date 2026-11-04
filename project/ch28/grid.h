// «Подземелье», глава 28: сетка для чего угодно — шаблон класса.
// Вместо ручного «y * width + x» — двумерное окно std::mdspan,
// а пара const/не-const методов at слилась в один (deducing this).
#pragma once

#include "position.h"

#include <concepts>
#include <mdspan>
#include <utility>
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

    // Одна функция на все случаи: Self — Grid&, const Grid& или Grid.
    template <typename Self>
    auto&& operator[](this Self&& self, int x, int y) {
        return std::forward<Self>(self).view()[y, x];      // mdspan: [строка, столбец]
    }
    template <typename Self>
    auto&& at(this Self&& self, Position p) {
        return std::forward<Self>(self)[p.x, p.y];
    }

private:
    // Окно на вектор: данные не копируются, размер берём свой.
    auto view() { return std::mdspan<T, std::dextents<int, 2>>{cells_.data(), height_, width_}; }
    auto view() const { return std::mdspan<const T, std::dextents<int, 2>>{cells_.data(), height_, width_}; }

    int width_ = 0;
    int height_ = 0;
    std::vector<T> cells_;     // не годится для T = bool: vector<bool> не отдаёт bool& (см. главу 19)
};

}  // namespace dungeon
