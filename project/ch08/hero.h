// «Подземелье», глава 8: герой. Инвариант: 0 <= hp <= max_hp, золото >= 0.
#pragma once

#include "position.h"

namespace dungeon {

class Hero {
public:
    Hero(Position start, int max_hp)
        : position_{start}, max_hp_{max_hp > 0 ? max_hp : 1}, hp_{max_hp_} {}

    Position position() const { return position_; }
    void move_to(Position p) { position_ = p; }

    int hp() const { return hp_; }
    int max_hp() const { return max_hp_; }
    bool alive() const { return hp_ > 0; }
    void take_damage(int amount);
    void heal(int amount);

    int gold() const { return gold_; }
    void add_gold(int amount);

private:
    Position position_;
    int max_hp_;
    int hp_;
    int gold_ = 0;
};

}  // namespace dungeon
