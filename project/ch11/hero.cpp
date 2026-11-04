// «Подземелье», глава 11: методы героя следят за инвариантом.
#include "hero.h"

#include <utility>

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

bool Hero::has_item(const Item& item) const {
    for (const Item& mine : items_) {
        if (mine == item) {
            return true;
        }
    }
    return false;
}

void Hero::add_item(Item item) {
    items_.push_back(std::move(item));   // перекладываем, а не копируем
}

const Item* Hero::best_item() const {
    const Item* best = nullptr;
    for (const Item& mine : items_) {
        if (best == nullptr || mine > *best) {
            best = &mine;
        }
    }
    return best;
}

}  // namespace dungeon
