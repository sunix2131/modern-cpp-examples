// Неверный аргумент consteval-функции ломает сборку, а не игру.
consteval int checked_bonus(int percent) {
    if (percent < 0 || percent > 100) {
        throw "бонус должен быть от 0 до 100";
    }
    return percent;
}

constexpr int bonus = checked_bonus(150);   // ошибка видна при компиляции

int main() {
    return bonus;
}

// build: expect-error
