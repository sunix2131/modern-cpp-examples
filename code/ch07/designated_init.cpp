// Назначенные инициализаторы (C++20): поля по именам.
#include <print>
#include <string>

struct Monster {
    std::string name;
    int hp = 1;
    int damage = 1;
    bool flying = false;
};

int main() {
    Monster bat{.name = "Летучая мышь", .hp = 3, .flying = true};   // damage — по умолчанию
    std::println("{}: HP {}, урон {}, летает: {}", bat.name, bat.hp, bat.damage, bat.flying);
}
