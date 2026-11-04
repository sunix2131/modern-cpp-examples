// «Подземелье», глава 27: правила игры.
#include "game.h"
#include "patrol.h"

#include <algorithm>
#include <functional>
#include <cstdlib>
#include <print>
#include <ranges>
#include <utility>

namespace dungeon {

namespace {
constexpr int chest_gold = 25;
constexpr int hero_strike = 3;
constexpr int sense_radius = 3;        // герой чует монстров на столько шагов
constexpr int sight_radius = 2;        // столько клеток вокруг видно сквозь туман

Offset step(Command command) {
    switch (command) {
        case Command::Up:    return {0, -1};
        case Command::Down:  return {0, 1};
        case Command::Left:  return {-1, 0};
        case Command::Right: return {1, 0};
        case Command::Drop:
        case Command::Inventory:
        case Command::Save:
        case Command::Load:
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

std::unique_ptr<Monster> make_monster(char symbol, Position p) {
    std::unique_ptr<Monster> monster;
    switch (symbol) {
        case 'g':
            monster = std::make_unique<Goblin>(p);
            monster->set_patrol(back_and_forth({1, 0}, 3));    // глава 26: три шага вправо и назад
            break;
        case 'r':
            monster = std::make_unique<Rat>(p);
            monster->set_patrol(back_and_forth({-1, 0}, 2));   // мечется влево-вправо
            break;
        default:
            break;
    }
    return monster;
}

std::vector<std::unique_ptr<Monster>> spawn_monsters(const Level& level) {
    std::vector<std::unique_ptr<Monster>> monsters;
    for (int y = 0; y < level.height(); ++y) {
        for (int x = 0; x < level.width(y); ++x) {
            Position p{x, y};
            if (auto monster = make_monster(level.symbol(p), p)) {
                monsters.push_back(std::move(monster));
            }
        }
    }
    return monsters;
}

std::flat_map<Position, Item> spawn_items(const Level& level) {
    std::flat_map<Position, Item> items;
    for (int y = 0; y < level.height(); ++y) {
        for (int x = 0; x < level.width(y); ++x) {
            if (level.symbol(Position{x, y}) == '!') {
                items.try_emplace(Position{x, y}, Item{.price = 15, .name = "Зелье лечения"});
            }
        }
    }
    return items;
}

Monster* monster_at(Game& game, Position p) {
    auto it = std::ranges::find_if(game.monsters, [p](const auto& m) { return m->position() == p; });
    return it != game.monsters.end() ? it->get() : nullptr;
}

const Monster* monster_at(const Game& game, Position p) {
    auto it = std::ranges::find(game.monsters, p, &Monster::position);   // проекция вместо лямбды
    return it != game.monsters.end() ? it->get() : nullptr;
}

namespace {

constexpr int junk_price = 3;          // всё дешевле — хлам

bool is_dead(const std::unique_ptr<Monster>& monster) {
    return !monster->alive();
}

// Убрать павших: erase_if удаляет элементы, для которых условие истинно.
void remove_dead(Game& game) {
    std::erase_if(game.monsters, is_dead);
}

void fight(Game& game, Monster& monster) {
    monster.take_hit(hero_strike);
    std::println("Вы бьёте: {} -{} HP.", monster.name(), hero_strike);
    if (monster.alive()) {
        monster.respond(game.hero);    // виртуальный вызов: ответит гоблин или крыса
        return;
    }
    std::println("Победа! {} больше не встанет.", monster.name());
    Item loot = monster.take_loot();
    std::println("На пол падает: {}.", loot.name);
    game.floor_items.insert_or_assign(monster.position(), std::move(loot));
    remove_dead(game);   // после этой строки ссылка monster висит — больше её не трогаем
}

}  // namespace

void reveal_around(Game& game) {
    Position hero = game.hero.position();
    for (int dy = -sight_radius; dy <= sight_radius; ++dy) {
        for (int dx = -sight_radius; dx <= sight_radius; ++dx) {
            Position p = hero + Offset{dx, dy};
            if (game.fog.inside(p)) {
                game.fog.at(p) = Fog::Seen;
            }
        }
    }
}

void reset_fog(Game& game) {
    game.fog = Grid<Fog>{game.level.max_width(), game.level.height(), Fog::Hidden};
    reveal_around(game);
}

Command parse_command(char c) {
    switch (c) {
        case 'w': return Command::Up;
        case 's': return Command::Down;
        case 'a': return Command::Left;
        case 'd': return Command::Right;
        case 'x': return Command::Drop;
        case 'i': return Command::Inventory;
        case 'v': return Command::Save;
        case 'l': return Command::Load;
        case 'q': return Command::Quit;
        default:  return Command::Unknown;
    }
}

namespace {

// Шагов от a до b, если ходить только по прямой (без диагоналей).
int steps_between(Position a, Position b) {
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

// «Рядом: …» — два ближайших монстра в радиусе чутья, одним конвейером.
void print_nearby(const Game& game) {
    Position hero = game.hero.position();
    auto close = game.monsters
        | std::views::filter([hero](const auto& m) { return steps_between(hero, m->position()) <= sense_radius; })
        | std::views::transform([hero](const auto& m) {
              return std::pair{steps_between(hero, m->position()), m->name()};
          })
        | std::ranges::to<std::vector>();
    if (close.empty()) {
        return;
    }
    std::ranges::sort(close);                          // пары: сначала по шагам, потом по имени
    std::print("Рядом:");
    for (const auto& [steps, name] : close | std::views::take(2)) {
        std::print(" {} ({} шаг.)", name, steps);
    }
    std::println();
}

}  // namespace

namespace {

// Метка «здесь что-то лежит» — тоже объект на карте.
struct FloorMarker {
    Position where;
    Position position() const { return where; }
    char symbol() const { return '*'; }
};

static_assert(MapObject<Hero>);
static_assert(MapObject<Monster>);
static_assert(MapObject<FloorMarker>);
static_assert(!MapObject<Item>);                     // у предмета нет позиции

}  // namespace

void draw(const Game& game) {
    Grid<char> canvas{game.level.max_width(), game.level.height(), ' '};
    for (int y = 0; y < game.level.height(); ++y) {           // 1) неподвижная карта
        for (int x = 0; x < game.level.width(y); ++x) {
            Position p{x, y};
            char c = game.level.symbol(p);
            bool gone = c == 'g' || c == 'r' || c == '!' ||
                        (game.level.cell(p) == Cell::Chest && game.chest_open);
            canvas.at(p) = gone ? ' ' : c;
        }
    }
    for (const auto& [pos, item] : game.floor_items) {         // 2) всё, что поверх
        stamp(canvas, FloorMarker{pos});
    }
    for (const auto& m : game.monsters) {
        stamp(canvas, *m);
    }
    stamp(canvas, game.hero);
    for (int y = 0; y < game.level.height(); ++y) {           // 3) туман и печать
        for (int x = 0; x < game.level.width(y); ++x) {
            Position p{x, y};
            std::print("{}", game.fog.at(p) == Fog::Hidden ? '?' : canvas.at(p));
        }
        std::println();
    }
    std::print("HP {}/{}  золото {}", game.hero.hp(), game.hero.max_hp(), game.hero.gold());
    if (const Item* best = game.hero.best_item()) {
        std::print("  сумка: {}, лучшее: {}", game.hero.items().size(), best->name);
    }
    std::println();
    print_nearby(game);
}

// Каждый монстр делает шаг своего маршрута, если клетка свободна.
// Занято — стоит на месте, а маршрут всё равно продвигается.
void move_monsters(Game& game) {
    for (const auto& m : game.monsters) {
        Position target = m->position() + m->next_step();
        bool free = game.level.cell(target) == Cell::Floor && target != game.hero.position() &&
                    monster_at(game, target) == nullptr;     // свою клетку тоже считаем занятой
        if (free) {
            m->move_to(target);
        }
    }
}

bool try_move(Game& game, Command command) {
    if (command != Command::Up && command != Command::Down && command != Command::Left &&
        command != Command::Right) {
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
    move_monsters(game);               // глава 26: мир отвечает на шаг героя
    reveal_around(game);
    return true;
}

void show_inventory(const Game& game) {
    std::vector<Item> sorted = game.hero.items();                         // копия: опись не меняет сумку
    std::ranges::sort(sorted, std::ranges::greater{}, &Item::price);      // дорогие вперёд
    int total = std::ranges::fold_left(sorted, 0, [](int sum, const Item& item) {
        return sum + item.price;
    });
    std::println("В сумке {} предметов на {} монет:", sorted.size(), total);
    for (const auto& [i, item] : std::views::enumerate(sorted)) {
        std::println("  {}. {:<18} {:>3}", i + 1, item.name, item.price);
    }
}

int drop_junk(Game& game) {
    std::vector<Item> junk = game.hero.drop_cheaper_than(junk_price);
    for (const Item& item : junk) {
        std::println("Вы выбрасываете: {}.", item.name);
    }
    return static_cast<int>(junk.size());
}

bool visit_cell(Game& game) {
    Position here = game.hero.position();
    if (game.floor_items.contains(here)) {
        std::println("Вы подбираете: {}.", game.floor_items.at(here).name);
        game.hero.add_item(std::move(game.floor_items.at(here)));
        game.floor_items.erase(here);
    }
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
