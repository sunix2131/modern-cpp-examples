// «Подземелье», глава 9: состояние игры и правила.
#pragma once

#include "hero.h"
#include "level.h"

namespace dungeon {

enum class Command { Up, Down, Left, Right, Quit, Unknown };

// Состояние партии: что меняется по ходу игры — собрано вместе.
struct Game {
    Level level;
    Hero hero;
    bool chest_open = false;
};

Command parse_command(char c);
void draw(const Game& game);
bool try_move(Game& game, Command command);   // true — шаг удался
bool visit_cell(Game& game);                  // true — игра окончена

}  // namespace dungeon
