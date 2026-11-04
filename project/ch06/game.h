// «Подземелье», глава 6: правила игры — движение и события на клетках.
#pragma once

#include "level.h"

namespace dungeon {

// Двигает героя, если там не стена. Возвращает true, если шаг удался.
bool try_move(const Level& level, int& x, int& y, char command);

// Что случилось на клетке. Возвращает true, если игра окончена.
bool visit_cell(const Level& level, int x, int y, int& hp, int& gold, bool& chest_open);

}  // namespace dungeon
