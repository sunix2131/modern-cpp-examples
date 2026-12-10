// «Подземелье», глава 18: монстры — иерархия классов. База задает общий интерфейс.
#pragma once

#include "hero.h"
#include "item.h"
#include "position.h"

#include <string>
#include <utility>

namespace dungeon {

class Monster {
public:
    Monster(const std::string& name, Position position, int hp, char symbol, Item loot)
        : name_{name}, position_{position}, hp_{hp}, symbol_{symbol}, loot_{std::move(loot)} {}
    virtual ~Monster() = default;                     // удаляем через указатель на базу

    Monster(const Monster&) = delete;                 // полиморфные объекты не копируем
    Monster& operator=(const Monster&) = delete;

    const std::string& name() const { return name_; }
    Position position() const { return position_; }
    int hp() const { return hp_; }
    bool alive() const { return hp_ > 0; }
    char symbol() const { return symbol_; }

    void take_hit(int damage) { hp_ = hp_ > damage ? hp_ - damage : 0; }
    Item take_loot() { return std::move(loot_); }

    // Ответ на удар, если монстр выжил. Каждый вид отвечает по-своему.
    virtual void respond(Hero& hero) = 0;

private:
    std::string name_;
    Position position_;
    int hp_;
    char symbol_;
    Item loot_;
};

class Goblin final : public Monster {
public:
    explicit Goblin(Position position);
    void respond(Hero& hero) override;
};

class Rat final : public Monster {
public:
    explicit Rat(Position position);
    void respond(Hero& hero) override;
};

}  // namespace dungeon
