// «Подземелье», глава 26: методы героя следят за инвариантом.
#include "hero.h"

#include <algorithm>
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
    return std::ranges::contains(items_, item);
}

void Hero::add_item(Item item) {
    items_.push_back(std::move(item));   // перекладываем, а не копируем
}

const Item* Hero::best_item() const {
    auto best = std::ranges::max_element(items_);   // сравнение Item через <=> (глава 9)
    return best != items_.end() ? &*best : nullptr;
}

std::vector<Item> Hero::drop_cheaper_than(int price) {
    std::vector<Item> dropped;
    for (auto it = items_.begin(); it != items_.end();) {
        if (it->price < price) {
            dropped.push_back(std::move(*it));   // забрать предмет…
            it = items_.erase(it);               // …и убрать его место; erase вернул следующий
        } else {
            ++it;
        }
    }
    return dropped;
}

}  // namespace dungeon
