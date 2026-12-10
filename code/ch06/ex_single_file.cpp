// Все пока в одном файле.
#include <print>

int heal(int hp, int amount, int max_hp) {
    int result = hp + amount;
    return result > max_hp ? max_hp : result;
}

int main() {
    std::println("HP: {}", heal(7, 5, 10));
}
