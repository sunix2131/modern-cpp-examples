// «Подземелье», глава 7: правила игры.
#include "game.h"

#include <print>

namespace dungeon {

namespace {
constexpr int chest_gold = 25;
constexpr int goblin_bite = 3;
}  // namespace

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
            if (x == game.hero.position().x && y == game.hero.position().y) {
                c = '@';
            } else if (game.level.cell(p) == Cell::Chest && game.chest_open) {
                c = ' ';
            }
            std::print("{}", c);
        }
        std::println();
    }
    std::println("HP {}/{}  золото {}", game.hero.hp(), game.hero.max_hp(), game.hero.gold());
}

bool try_move(Game& game, Command command) {
    Position next = game.hero.position();
    switch (command) {
        case Command::Up:    next.y = next.y - 1; break;
        case Command::Down:  next.y = next.y + 1; break;
        case Command::Left:  next.x = next.x - 1; break;
        case Command::Right: next.x = next.x + 1; break;
        case Command::Quit:
        case Command::Unknown: return false;
    }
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
            }
            return false;
        case Cell::Goblin:
            game.hero.take_damage(goblin_bite);
            std::println("Гоблин кусается! -{} HP.", goblin_bite);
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
