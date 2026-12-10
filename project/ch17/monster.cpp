// «Подземелье», глава 17: поведение конкретных монстров.
#include "monster.h"

#include <print>

namespace dungeon {

Goblin::Goblin(Position position)
    : Monster{"Гоблин", position, 5, 'g', Item{.price = 5, .name = "Ухо гоблина"}} {}

void Goblin::respond(Hero& hero) {
    constexpr int bite = 3;
    hero.take_damage(bite);
    std::println("{} бьет дубиной! -{} HP.", name(), bite);
}

Rat::Rat(Position position)
    : Monster{"Крыса", position, 4, 'r', Item{.price = 1, .name = "Крысиный хвост"}} {}

void Rat::respond(Hero& hero) {
    constexpr int bite = 1;
    hero.take_damage(bite);
    std::println("{} пищит и кусает за пятку! -{} HP.", name(), bite);
}

}  // namespace dungeon
