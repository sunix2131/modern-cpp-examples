// Сквозной проект «Подземелье», состояние после главы 6:
// программа разделена на файлы, всё игровое — в пространстве имён dungeon.
#include "game.h"
#include "level.h"

#include <iostream>
#include <print>

int main() {
    const dungeon::Level& level = dungeon::first_level;
    int hero_x = 1;
    int hero_y = 1;
    int hp = 10;
    int gold = 0;
    bool chest_open = false;

    while (true) {
        dungeon::draw(level, hero_x, hero_y, hp, gold, chest_open);
        std::print("Ход (w/a/s/d, q — выход): ");
        char command = 'q';
        if (!(std::cin >> command) || command == 'q') {
            std::println("До встречи!");
            return 0;
        }
        std::println("{}", command);
        if (dungeon::try_move(level, hero_x, hero_y, command) &&
            dungeon::visit_cell(level, hero_x, hero_y, hp, gold, chest_open)) {
            return 0;
        }
    }
}
