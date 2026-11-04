// «Подземелье», глава 28: состояние игры и правила.
#pragma once

#include "hero.h"
#include "grid.h"
#include "level.h"
#include "map_object.h"
#include "monster.h"

#include <flat_map>
#include <memory>
#include <vector>

namespace dungeon {

enum class Fog : unsigned char { Hidden, Seen };   // не bool — см. Grid

enum class Command { Up, Down, Left, Right, Drop, Inventory, Save, Load, Quit, Unknown };

// Состояние партии: что меняется по ходу игры — собрано вместе.
struct Game {
    Level level;
    Hero hero;
    std::vector<Item> chest_loot{};   // что лежит в сундуке
    std::vector<std::unique_ptr<Monster>> monsters{}; // игра — единственный хозяин монстров
    std::flat_map<Position, Item> floor_items{};      // что лежит на полу и где (глава 27: flat_map)
    Grid<Fog> fog{};                                  // что герой уже видел
    bool chest_open = false;
};

std::vector<Item> first_chest_loot();
std::unique_ptr<Monster> make_monster(char symbol, Position p);   // nullptr — не монстр
std::vector<std::unique_ptr<Monster>> spawn_monsters(const Level& level);
std::flat_map<Position, Item> spawn_items(const Level& level);

// Наблюдатели: указатель на монстра в клетке или nullptr. Владение не передаётся.
Monster* monster_at(Game& game, Position p);
const Monster* monster_at(const Game& game, Position p);

void reset_fog(Game& game);                   // всё скрыть и открыть вокруг героя
void reveal_around(Game& game);               // открыть клетки рядом с героем
Command parse_command(char c);
void draw(const Game& game);
void move_monsters(Game& game);               // глава 26: шаг патрулей
bool try_move(Game& game, Command command);   // true — шаг удался
int drop_junk(Game& game);                    // выбросить дешёвое, вернёт сколько
void show_inventory(const Game& game);        // опись сумки по убыванию цены
bool visit_cell(Game& game);                  // true — игра окончена

}  // namespace dungeon
