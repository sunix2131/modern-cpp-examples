// Читаем числа, пока не встретим 0, и считаем сумму.
#include <iostream>
#include <print>

int main() {
    int total = 0;
    int number = 0;
    std::println("Вводи монеты, 0 — конец:");
    while (std::cin >> number && number != 0) {
        total = total + number;
    }
    std::println("Всего монет: {}", total);
}

// build: stdin=read_numbers.in
