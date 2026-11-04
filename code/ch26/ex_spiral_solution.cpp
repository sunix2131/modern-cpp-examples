// Обход спиралью — генератор без полей.
#include <generator>
#include <print>
#include <ranges>

struct Position {
    int x = 0;
    int y = 0;
};

std::generator<Position> spiral() {
    Position p{0, 0};
    co_yield p;                                     // центр
    int dx = 1, dy = 0;                             // начинаем вправо
    for (int length = 1; ; ++length) {              // длины отрезков: 1, 1, 2, 2, 3, 3, …
        for (int side = 0; side < 2; ++side) {
            for (int i = 0; i < length; ++i) {
                p.x += dx;
                p.y += dy;
                co_yield p;
            }
            int turned_dx = -dy;                    // поворот на 90° по часовой (y растёт вниз)
            dy = dx;
            dx = turned_dx;
        }
    }
}

int main() {
    for (Position p : spiral() | std::views::take(10)) {
        std::print("({},{}) ", p.x, p.y);
    }
    std::println();
}
