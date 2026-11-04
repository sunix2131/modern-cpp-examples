// «Подземелье», глава 6: реализация карты.
#include "level.h"

#include <print>

namespace dungeon {

bool is_inside(const Level& level, int x, int y) {
    return y >= 0 && y < static_cast<int>(level.size()) &&
           x >= 0 && x < static_cast<int>(level[y].size());
}

char cell_at(const Level& level, int x, int y) {
    if (!is_inside(level, x, y)) {
        return '#';
    }
    return level[y][x];
}

void draw(const Level& level, int hero_x, int hero_y, int hp, int gold, bool chest_open) {
    for (int y = 0; y < static_cast<int>(level.size()); ++y) {
        for (int x = 0; x < static_cast<int>(level[y].size()); ++x) {
            char c = cell_at(level, x, y);
            if (x == hero_x && y == hero_y) {
                c = '@';
            } else if (c == '$' && chest_open) {
                c = ' ';
            }
            std::print("{}", c);
        }
        std::println();
    }
    std::println("HP {}  золото {}", hp, gold);
}

}  // namespace dungeon
