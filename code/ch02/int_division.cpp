// Деление целых отбрасывает дробную часть.
#include <print>

int main() {
    int coins = 7;
    int players = 2;
    std::println("7 / 2   = {}", coins / players);    // целое деление
    std::println("7 % 2   = {}", coins % players);    // остаток
    std::println("7 / 2.0 = {}", coins / 2.0);        // одно из чисел дробное
    std::println("-7 / 2  = {}", -7 / 2);             // округление к нулю
}
