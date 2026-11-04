// greet() определена дважды — ошибка компоновки.
#include <print>

void greet();

int main() {
    std::println("Начинаем.");
    greet();
}

// build: expect-error
