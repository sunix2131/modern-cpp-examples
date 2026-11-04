// Смотрим на стек вызовов: где лежат локальные переменные каждой функции.
#include <print>

void level3() {
    int c = 3;
    std::println("    level3: адрес c = {}", static_cast<const void*>(&c));
}

void level2() {
    int b = 2;
    std::println("  level2: адрес b = {}", static_cast<const void*>(&b));
    level3();
}

int main() {
    int a = 1;
    std::println("main:   адрес a = {}", static_cast<const void*>(&a));
    level2();
    std::println("снова main, a = {}", a);
}

// build: output-varies
