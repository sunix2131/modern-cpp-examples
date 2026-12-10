// if с инициализатором (C++17): переменная живет только внутри if/else.
#include <print>

int roll_damage() { return 7; }

int main() {
    if (int damage = roll_damage(); damage > 5) {
        std::println("Сильный удар: {}", damage);
    } else {
        std::println("Слабый удар: {}", damage);
    }
    // здесь damage уже не существует
}
