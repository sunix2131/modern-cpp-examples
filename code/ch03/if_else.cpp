// Развилка: if / else if / else и логические операторы.
#include <print>

int main() {
    int hp = 3;
    bool has_potion = true;

    if (hp <= 0) {
        std::println("Герой пал.");
    } else if (hp < 5 && has_potion) {
        std::println("Здоровья мало, но есть зелье — пьём!");
    } else if (hp < 5) {
        std::println("Здоровья мало, зелья нет. Бежим!");
    } else {
        std::println("Всё в порядке.");
    }

    bool is_night = false;
    if (!is_night || has_potion) {
        std::println("Можно идти дальше.");
    }
}
