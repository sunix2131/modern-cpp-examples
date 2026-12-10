// «Подземелье», глава 28: монстры — иерархия классов. База задает общий интерфейс.
#pragma once

#include "hero.h"
#include "item.h"
#include "patrol.h"
#include "position.h"

#include <string>
#include <utility>

namespace dungeon {

class Monster {
public:
    // clang-tidy, modernize-pass-by-value: имя — по значению и move.
    Monster(std::string name, Position position, int hp, char symbol, Item loot)
        : name_{std::move(name)}, position_{position}, hp_{hp}, symbol_{symbol}, loot_{std::move(loot)} {}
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

    // Патруль. Маршрут — корутина-генератор шагов; без маршрута монстр стоит.
    void set_patrol(Route route) { patrol_ = std::move(route); }
    Offset next_step() { return patrol_.next(); }     // {0, 0}, если маршрута нет
    void move_to(Position p) { position_ = p; }

    // Ответ на удар, если монстр выжил. Каждый вид отвечает по-своему.
    virtual void respond(Hero& hero) = 0;

private:
    std::string name_;
    Position position_;
    int hp_;
    char symbol_;
    Item loot_;
    Route patrol_;                                    // глава 26: маршрут с «закладкой» внутри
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
