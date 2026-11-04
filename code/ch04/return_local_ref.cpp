// Возврат ссылки на локальную переменную (в C++23 — ошибка).
#include <print>

int& make_bonus() {
    int bonus = 5;
    return bonus;     // так нельзя: bonus умрёт вместе с кадром функции
}

int main() {
    int& b = make_bonus();
    std::println("{}", b);
}

// build: expect-error
