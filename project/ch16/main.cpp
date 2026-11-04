// Сквозной проект «Подземелье», состояние после главы 16:
// views: опись с номерами, строка «рядом» — ближайшие монстры конвейером.
#include "game.h"
#include "game_log.h"

#include <format>
#include <iostream>
#include <print>

int main() {
    dungeon::GameLog log{"dungeon.log"};
    dungeon::Level level{dungeon::first_level};
    dungeon::Game game{
        .level = level,
        .hero = dungeon::Hero{dungeon::Position{1, 1}, 10},
        .chest_loot = dungeon::first_chest_loot(),
        .monsters = dungeon::spawn_monsters(level),
        .floor_items = dungeon::spawn_items(level),
    };

    while (true) {
        dungeon::draw(game);
        std::print("Ход (w/a/s/d, i — сумка, x — выбросить хлам, q — выход): ");
        char input = 'q';
        if (!(std::cin >> input)) {
            input = 'q';
        }
        std::println("{}", input);

        dungeon::Command command = dungeon::parse_command(input);
        if (command == dungeon::Command::Quit) {
            log.write("игрок вышел");
            std::println("До встречи!");
            return 0;                       // log всё равно запишет итог: сработает деструктор
        }
        if (command == dungeon::Command::Inventory) {
            dungeon::show_inventory(game);
            continue;
        }
        if (command == dungeon::Command::Drop) {
            int dropped = dungeon::drop_junk(game);
            log.write(std::format("выброшено предметов: {}", dropped));
            continue;
        }
        if (command == dungeon::Command::Unknown) {
            std::println("Не понимаю '{}'", input);
            continue;
        }
        if (dungeon::try_move(game, command)) {
            auto [x, y] = game.hero.position();
            log.write(std::format("ход '{}' -> ({}, {}), HP {}", input, x, y, game.hero.hp()));
            if (dungeon::visit_cell(game)) {
                log.write(std::format("конец игры, золото {}", game.hero.gold()));
                return 0;
            }
        }
        if (!game.hero.alive()) {
            std::println("Герой пал.");
            log.write("герой пал в бою");
            return 0;
        }
    }
}
