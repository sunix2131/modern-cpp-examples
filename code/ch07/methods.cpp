// Функции-члены: структура умеет что-то делать со своими данными.
#include <print>

struct Position {
    int x = 0;
    int y = 0;

    Position moved(int dx, int dy) const {   // const: не меняет *этот* объект
        return Position{x + dx, y + dy};
    }

    void shift(int dx, int dy) {             // не const: меняет объект
        x = x + dx;
        y = y + dy;
    }
};

int main() {
    Position hero{1, 1};
    Position next = hero.moved(1, 0);
    hero.shift(0, 1);
    std::println("next ({}, {}), hero ({}, {})", next.x, next.y, hero.x, hero.y);
}
