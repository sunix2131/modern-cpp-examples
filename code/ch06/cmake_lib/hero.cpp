// Герой начинает с золотом по числу стен (просто ради примера).
#include "hero.h"

#include "level.h"

namespace dungeon {
int start_gold(int width, int height) {
    return count_walls(width, height);
}
}  // namespace dungeon
