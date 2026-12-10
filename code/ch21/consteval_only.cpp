// consteval — только при компиляции; constinit — инициализация до запуска.
#include <print>
#include <string_view>

consteval int checked_bonus(int percent) {
    if (percent < 0 || percent > 100) {
        throw "бонус должен быть от 0 до 100";      // бросок при компиляции = ошибка сборки
    }
    return percent;
}

constinit int high_score = checked_bonus(42);       // глобальная, значение готово еще до main

int main() {
    constexpr int bonus = checked_bonus(25);
    std::println("бонус {}, рекорд {}", bonus, high_score);
    high_score = high_score + 1;                    // constinit — не const: менять можно
    std::println("новый рекорд {}", high_score);
}
