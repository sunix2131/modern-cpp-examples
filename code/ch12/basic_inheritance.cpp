// Наследование: гоблин «является» существом и умеет всё, что умеет существо.
#include <print>
#include <string>

class Creature {
public:
    Creature(const std::string& name, int hp) : name_{name}, hp_{hp} {}

    const std::string& name() const { return name_; }
    int hp() const { return hp_; }
    void take_hit(int damage) { hp_ = hp_ > damage ? hp_ - damage : 0; }

private:
    std::string name_;
    int hp_;
};

class Goblin : public Creature {                     // Goblin — наследник Creature
public:
    explicit Goblin(int bite) : Creature{"гоблин", 5}, bite_{bite} {}   // сначала строим базу
    int bite() const { return bite_; }               // своё, чего нет у базы

private:
    int bite_;
};

int main() {
    Goblin g{3};
    g.take_hit(2);                                   // унаследованный метод
    std::println("{}: {} HP, укус {}", g.name(), g.hp(), g.bite());

    Creature& any = g;                               // гоблин годится везде, где ждут существо
    any.take_hit(10);
    std::println("{}: {} HP", any.name(), g.hp());
}
