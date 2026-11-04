// Пространства имён: вложенные, using-объявление, псевдоним.
#include <print>

namespace dungeon {
constexpr int max_hp = 10;

namespace combat {                 // вложенное
int damage(int attack) { return attack * 2; }
}  // namespace combat
}  // namespace dungeon

namespace dungeon::loot {          // короткая запись вложенного (C++17)
int chest() { return 25; }
}  // namespace dungeon::loot

int main() {
    std::println("макс. HP: {}", dungeon::max_hp);
    std::println("урон: {}", dungeon::combat::damage(3));

    using dungeon::loot::chest;    // «дальше chest — это dungeon::loot::chest»
    std::println("сундук: {}", chest());

    namespace fight = dungeon::combat;   // псевдоним длинного имени
    std::println("урон: {}", fight::damage(5));
}
