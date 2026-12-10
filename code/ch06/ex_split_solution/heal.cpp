// Реализация — в своем .cpp, который включает свой заголовок.
#include "heal.h"

namespace dungeon {
int heal(int hp, int amount, int max_hp) {
    int result = hp + amount;
    return result > max_hp ? max_hp : result;
}
}  // namespace dungeon
