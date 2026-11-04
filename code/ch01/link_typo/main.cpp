// Программа из двух файлов не собирается.
#include <print>

void greet();

int main() {
    std::println("Начинаем.");
    greet();
}

// build: expect-error
