// Передача по значению: функция работает с копией.
#include <print>

void move_right(int x) {
    x = x + 1;                                   // меняем копию
    std::println("  внутри move_right: x = {}", x);
}

int main() {
    int hero_x = 3;
    move_right(hero_x);
    std::println("после вызова: hero_x = {}", hero_x);  // не изменился!
}
