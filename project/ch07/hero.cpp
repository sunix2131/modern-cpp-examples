// «Подземелье», глава 7: методы героя следят за инвариантом.
#include "hero.h"

namespace dungeon {

void Hero::take_damage(int amount) {
    if (amount < 0) {
        return;
    }
    hp_ = hp_ - amount;
    if (hp_ < 0) {
        hp_ = 0;
    }
}

void Hero::heal(int amount) {
    if (amount < 0) {
        return;
    }
    hp_ = hp_ + amount;
    if (hp_ > max_hp_) {
        hp_ = max_hp_;
    }
}

void Hero::add_gold(int amount) {
    if (amount > 0) {
        gold_ = gold_ + amount;
    }
}

}  // namespace dungeon
