// Без virtual через ссылку на базу вызывается версия базы.
#include <print>

struct Creature {
    void act() const { std::println("существо стоит"); }
};

struct Goblin : Creature {
    void act() const { std::println("гоблин кусается"); }   // это не замена, а сокрытие
};

void turn(const Creature& c) {
    c.act();
}

int main() {
    Goblin g;
    g.act();          // гоблин кусается
    turn(g);          // существо стоит — сюрприз!
}
