// «Подземелье», глава 12: предмет — тип-значение. Сравнение: сначала цена, потом имя.
#pragma once

#include <compare>
#include <string>

namespace dungeon {

struct Item {
    int price = 0;            // поля сравниваются в порядке объявления
    std::string name;

    auto operator<=>(const Item&) const = default;
};

}  // namespace dungeon
