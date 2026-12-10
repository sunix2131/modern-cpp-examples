// Переменная без начального значения.
#include <print>

int main() {
    int gold;           // так нельзя: в коробке мусор
    gold = gold + 10;   // читаем мусор — неопределенное поведение
    std::println("золото: {}", gold);
}

// build: expect-warning
// build: no-run
