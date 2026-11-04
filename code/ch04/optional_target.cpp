// Когда указатель уместен: «объекта может не быть».
#include <print>

void heal(int& hp, int* potions) {        // зелья — по желанию
    if (potions != nullptr && *potions > 0) {
        *potions = *potions - 1;
        hp = hp + 5;
        std::println("Выпито зелье. HP {}, зелий осталось {}", hp, *potions);
    } else {
        std::println("Нечем лечиться. HP {}", hp);
    }
}

int main() {
    int hp = 3;
    int potions = 1;
    heal(hp, &potions);      // зелья есть
    heal(hp, &potions);      // кончились
    heal(hp, nullptr);       // у этого героя сумки нет вовсе
}
