// Переполнение знакового int — неопределённое поведение.
// Запускай с -fsanitize=undefined, чтобы увидеть, как санитайзер его ловит.
#include <limits>
#include <print>

int main() {
    int gold = std::numeric_limits<int>::max();
    std::println("золота: {}", gold);
    gold = gold + 1;  // так нельзя: int не помещает результат
    std::println("золота: {}", gold);
}

// build: no-run
