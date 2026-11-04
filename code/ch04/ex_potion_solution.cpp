// Выпить зелье.
#include <print>

void drink_potion(int& hp, int max_hp, int& potions) {
    if (potions <= 0) {
        std::println("Зелий нет.");
        return;
    }
    potions = potions - 1;
    hp = hp + 5;
    if (hp > max_hp) {
        hp = max_hp;
    }
    std::println("Выпито зелье: HP {}/{}, зелий {}", hp, max_hp, potions);
}

int main() {
    int hp = 4;
    int potions = 2;
    drink_potion(hp, 10, potions);   // 4 + 5 = 9
    drink_potion(hp, 10, potions);   // 9 + 5 = 14 → 10
    drink_potion(hp, 10, potions);   // зелий нет
}
