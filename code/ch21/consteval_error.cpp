// consteval нельзя вызвать со значением, известным только при запуске.
#include <iostream>

consteval int checked_bonus(int percent) {
    return percent;
}

int main() {
    int percent = 0;
    std::cin >> percent;
    return checked_bonus(percent);     // percent неизвестен при компиляции
}

// build: expect-error
