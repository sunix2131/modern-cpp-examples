// Сквозной проект «Подземелье», состояние после главы 7:
// герой — класс с инвариантом, клетки и команды — enum class, состояние — struct Game.
#include "game.h"

#include <iostream>
#include <print>

int main() {
    dungeon::Game game{
        .level = dungeon::Level{dungeon::first_level},
        .hero = dungeon::Hero{dungeon::Position{1, 1}, 10},
    };

    while (true) {
        dungeon::draw(game);
        std::print("Ход (w/a/s/d, q — выход): ");
        char input = 'q';
        if (!(std::cin >> input)) {
            input = 'q';
        }
        std::println("{}", input);

        dungeon::Command command = dungeon::parse_command(input);
        if (command == dungeon::Command::Quit) {
            std::println("До встречи!");
            return 0;
        }
        if (command == dungeon::Command::Unknown) {
            std::println("Не понимаю '{}'", input);
            continue;
        }
        if (dungeon::try_move(game, command) && dungeon::visit_cell(game)) {
            return 0;
        }
    }
}
