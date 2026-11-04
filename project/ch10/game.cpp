// «Подземелье», глава 10: правила игры.
#include "game.h"

#include <print>
#include <utility>

namespace dungeon {

namespace {
constexpr int chest_gold = 25;
constexpr int goblin_bite = 3;
const Item goblin_ear{.price = 5, .name = "Ухо гоблина"};

Offset step(Command command) {
    switch (command) {
        case Command::Up:    return {0, -1};
        case Command::Down:  return {0, 1};
        case Command::Left:  return {-1, 0};
        case Command::Right: return {1, 0};
        case Command::Quit:
        case Command::Unknown: break;
    }
    return {0, 0};
}
}  // namespace

std::vector<Item> first_chest_loot() {
    return {
        Item{.price = 40, .name = "Меч +1"},
        Item{.price = 15, .name = "Зелье лечения"},
        Item{.price = 60, .name = "Карта подземелья"},
    };
}

Command parse_command(char c) {
    switch (c) {
        case 'w': return Command::Up;
        case 's': return Command::Down;
        case 'a': return Command::Left;
        case 'd': return Command::Right;
        case 'q': return Command::Quit;
        default:  return Command::Unknown;
    }
}

void draw(const Game& game) {
    for (int y = 0; y < game.level.height(); ++y) {
        for (int x = 0; x < game.level.width(y); ++x) {
            Position p{x, y};
            char c = game.level.symbol(p);
            if (p == game.hero.position()) {
                c = '@';
            } else if (game.level.cell(p) == Cell::Chest && game.chest_open) {
                c = ' ';
            }
            std::print("{}", c);
        }
        std::println();
    }
    std::print("HP {}/{}  золото {}", game.hero.hp(), game.hero.max_hp(), game.hero.gold());
    if (const Item* best = game.hero.best_item()) {
        std::print("  сумка: {}, лучшее: {}", game.hero.items().size(), best->name);
    }
    std::println();
}

bool try_move(Game& game, Command command) {
    if (command == Command::Quit || command == Command::Unknown) {
        return false;
    }
    Position next = game.hero.position() + step(command);
    if (game.level.cell(next) == Cell::Wall) {
        std::println("Бум! Там стена.");
        return false;
    }
    game.hero.move_to(next);
    return true;
}

bool visit_cell(Game& game) {
    switch (game.level.cell(game.hero.position())) {
        case Cell::Chest:
            if (!game.chest_open) {
                game.chest_open = true;
                game.hero.add_gold(chest_gold);
                std::println("Сундук! +{} золота.", chest_gold);
                for (Item& item : game.chest_loot) {
                    std::println("  берёте: {}", item.name);
                    game.hero.add_item(std::move(item));   // перекладываем — без копии
                }
                game.chest_loot.clear();   // остались «пустые» предметы — убираем их
            }
            return false;
        case Cell::Goblin:
            game.hero.take_damage(goblin_bite);
            std::println("Гоблин кусается! -{} HP.", goblin_bite);
            if (!game.hero.has_item(goblin_ear)) {
                game.hero.add_item(goblin_ear);
                std::println("Вы отрываете трофей: {}.", goblin_ear.name);
            }
            if (!game.hero.alive()) {
                std::println("Герой пал.");
                return true;
            }
            return false;
        case Cell::Exit:
            std::println("Выход найден! Золота собрано: {}.", game.hero.gold());
            return true;
        case Cell::Wall:
        case Cell::Floor:
            return false;
    }
    return false;
}

}  // namespace dungeon
