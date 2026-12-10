// «Подземелье», глава 23: концепт «объект на карте» и холст, на котором их рисуют.
#pragma once

#include "grid.h"
#include "position.h"

#include <concepts>

namespace dungeon {

// Все, у чего есть позиция и символ, можно нарисовать на карте.
template <typename T>
concept MapObject = requires(const T& obj) {
    { obj.position() } -> std::same_as<Position>;
    { obj.symbol() } -> std::convertible_to<char>;
};

// Нарисовать объект на холсте (если он внутри).
template <MapObject T>
void stamp(Grid<char>& canvas, const T& obj) {
    if (canvas.inside(obj.position())) {
        canvas.at(obj.position()) = obj.symbol();
    }
}

}  // namespace dungeon
