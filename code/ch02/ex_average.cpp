// Среднее золото на игрока считается неверно.
#include <print>

int main() {
    int total_gold = 7;
    int players = 2;
    double average = total_gold / players;
    std::println("в среднем: {}", average);  // ожидали 3.5
}
