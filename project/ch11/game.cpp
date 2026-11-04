// «Подземелье», глава 11: правила игры.
#include "game.h"

#include <print>
#include <utility>

namespace dungeon {

namespace {
constexpr int chest_gold = 25;
constexpr int hero_strike = 3;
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

std::vector<std::unique_ptr<Monster>> spawn_monsters(const Level& level) {
    std::vector<std::unique_ptr<Monster>> monsters;
    for (int y = 0; y < level.height(); ++y) {
        for (int x = 0; x < level.width(y); ++x) {
            if (level.symbol(Position{x, y}) == 'g') {
                monsters.push_back(std::make_unique<Monster>(Monster{
                    .name = "Гоблин", .position = {x, y}, .hp = 5, .bite = 3, .symbol = 'g'}));
            }
        }
    }
    return monsters;
}

Monster* monster_at(Game& game, Position p) {
    for (auto& m : game.monsters) {
        if (m->position == p) {
            return m.get();
        }
    }
    return nullptr;
}

const Monster* monster_at(const Game& game, Position p) {
    for (const auto& m : game.monsters) {
        if (m->position == p) {
            return m.get();
        }
    }
    return nullptr;
}

namespace {

// Убрать павших: живых перекладываем, остальные удаляются вместе со старым вектором.
void remove_dead(Game& game) {
    std::vector<std::unique_ptr<Monster>> alive;
    for (auto& m : game.monsters) {
        if (m->alive()) {
            alive.push_back(std::move(m));
        }
    }
    game.monsters = std::move(alive);
}

void fight(Game& game, Monster& monster) {
    monster.hp = monster.hp - hero_strike;
    std::println("Вы бьёте: {} -{} HP.", monster.name, hero_strike);
    if (monster.alive()) {
        game.hero.take_damage(monster.bite);
        std::println("{} кусается! -{} HP.", monster.name, monster.bite);
        return;
    }
    std::println("{} повержен!", monster.name);
    if (!game.hero.has_item(goblin_ear)) {
        game.hero.add_item(goblin_ear);
        std::println("Вы забираете трофей: {}.", goblin_ear.name);
    }
    remove_dead(game);   // после этой строки ссылка monster висит — больше её не трогаем
}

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
            if (p == game.hero.position()) {
                c = '@';
            } else if (const Monster* m = monster_at(game, p)) {
                c = m->symbol;
            } else if (c == 'g') {
                c = ' ';                       // монстр отсюда ушёл навсегда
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
    if (Monster* monster = monster_at(game, next)) {
        fight(game, *monster);         // в клетке монстр — вместо шага бой
        return false;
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
                for (Item& item : game.chest_loot) {
                    std::println("  берёте: {}", item.name);
                    game.hero.add_item(std::move(item));   // перекладываем — без копии
                }
                game.chest_loot.clear();   // остались «пустые» предметы — убираем их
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
