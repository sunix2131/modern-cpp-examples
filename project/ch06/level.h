// «Подземелье», глава 6: всё про карту уровня.
#pragma once

#include <array>
#include <string_view>

namespace dungeon {

using Level = std::array<std::string_view, 5>;

// Первый уровень. inline: определение в заголовке, одно на всю программу.
inline constexpr Level first_level = {
    "#########",
    "#   .  $#",
    "#  ###  ",
    "#  g   >#",
    "#########",
};

bool is_inside(const Level& level, int x, int y);
char cell_at(const Level& level, int x, int y);
void draw(const Level& level, int hero_x, int hero_y, int hp, int gold, bool chest_open);

}  // namespace dungeon
