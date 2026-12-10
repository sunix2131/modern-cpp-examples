// «Подземелье», глава 25: герой. Инвариант: 0 <= hp <= max_hp, золото >= 0.
#pragma once

#include "item.h"
#include "position.h"

#include <vector>

namespace dungeon {

class Hero {
public:
    Hero(Position start, int max_hp)
        : position_{start}, max_hp_{max_hp > 0 ? max_hp : 1}, hp_{max_hp_} {}

    Position position() const { return position_; }
    char symbol() const { return '@'; }
    void move_to(Position p) { position_ = p; }

    int hp() const { return hp_; }
    int max_hp() const { return max_hp_; }
    bool alive() const { return hp_ > 0; }
    void take_damage(int amount);
    void heal(int amount);

    int gold() const { return gold_; }
    void add_gold(int amount);

    // Сумка: копируется вместе с героем — правило нуля, ничего не пишем.
    const std::vector<Item>& items() const { return items_; }
    bool has_item(const Item& item) const;
    void add_item(Item item);           // берет предмет во владение
    const Item* best_item() const;      // самый ценный или nullptr, если сумка пуста
    std::vector<Item> drop_cheaper_than(int price);   // вынуть из сумки все дешевле price

private:
    Position position_;
    int max_hp_;
    int hp_;
    int gold_ = 0;
    std::vector<Item> items_;
};

}  // namespace dungeon
