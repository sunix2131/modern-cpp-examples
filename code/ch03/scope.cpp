// Область видимости: переменная живет до закрывающей скобки своего блока.
#include <print>

int main() {
    int gold = 10;
    {
        int bonus = 5;                 // bonus виден только внутри этих скобок
        gold = gold + bonus;
        std::println("внутри блока: gold = {}, bonus = {}", gold, bonus);
    }
    // std::println("{}", bonus);      // ошибка: bonus здесь уже не существует
    std::println("снаружи: gold = {}", gold);

    for (int i = 0; i < 2; ++i) {      // i живет только внутри цикла
        std::println("i = {}", i);
    }
}
