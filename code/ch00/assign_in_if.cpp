// Компилятор собирает этот код, но предупреждает.
#include <print>

int main() {
    int lives = 3;
    if (lives = 0) {  // так нельзя: это присваивание, а не сравнение
        std::println("Игра окончена");
    }
    std::println("Жизней: {}", lives);
}

// build: expect-warning
