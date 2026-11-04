// Реализация библиотеки уровня.
#include "level.h"

namespace dungeon {
int count_walls(int width, int height) {
    return 2 * width + 2 * (height - 2);
}
}  // namespace dungeon
