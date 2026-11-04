// Опечатка в имени функции из библиотеки.
#include <print>

int main() {
    std::printn("Привет!");  // так нельзя: такой функции нет
}

// build: expect-error
