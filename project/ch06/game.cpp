// «Подземелье», глава 6: реализация правил.
#include "game.h"

#include <print>

namespace dungeon {

namespace {
// Внутренняя кухня этого файла: снаружи не видна (безымянное пространство имён).
constexpr int chest_gold = 25;
constexpr int goblin_bite = 3;
}  // namespace

bool try_move(const Level& level, int& x, int& y, char command) {
    int new_x = x;
    int new_y = y;
    switch (command) {
        case 'w': new_y = new_y - 1; break;
        case 's': new_y = new_y + 1; break;
        case 'a': new_x = new_x - 1; break;
        case 'd': new_x = new_x + 1; break;
        default: return false;
    }
    if (cell_at(level, new_x, new_y) == '#') {
        std::println("Бум! Там стена.");
        return false;
    }
    x = new_x;
    y = new_y;
    return true;
}

bool visit_cell(const Level& level, int x, int y, int& hp, int& gold, bool& chest_open) {
    char here = cell_at(level, x, y);
    if (here == '$' && !chest_open) {
        chest_open = true;
        gold = gold + chest_gold;
        std::println("Сундук! +{} золота.", chest_gold);
    } else if (here == 'g') {
        hp = hp - goblin_bite;
        std::println("Гоблин кусается! -{} HP.", goblin_bite);
        if (hp <= 0) {
            std::println("Герой пал.");
            return true;
        }
    } else if (here == '>') {
        std::println("Выход найден! Золота собрано: {}.", gold);
        return true;
    }
    return false;
}

}  // namespace dungeon
