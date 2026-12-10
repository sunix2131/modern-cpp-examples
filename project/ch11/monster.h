// «Подземелье», глава 11: монстр. Живет в куче, владеет им игра.
#pragma once

#include "position.h"

#include <string>

namespace dungeon {

struct Monster {
    std::string name;
    Position position;
    int hp = 1;
    int bite = 1;
    char symbol = 'm';

    bool alive() const { return hp > 0; }
};

}  // namespace dungeon
