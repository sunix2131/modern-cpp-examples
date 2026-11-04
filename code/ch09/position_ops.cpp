// Перегрузка операторов: позиция + смещение, ==.
#include <print>

struct Offset {
    int dx = 0;
    int dy = 0;
};

struct Position {
    int x = 0;
    int y = 0;

    Position& operator+=(Offset d) {        // меняет саму позицию
        x = x + d.dx;
        y = y + d.dy;
        return *this;
    }
    bool operator==(const Position&) const = default;   // сравнить все поля по порядку
};

Position operator+(Position p, Offset d) {  // новая позиция; p — уже копия
    p += d;
    return p;
}

int main() {
    constexpr Offset right{1, 0};
    constexpr Offset down{0, 1};

    Position hero{1, 1};
    Position next = hero + right;
    std::println("из ({}, {}) вправо: ({}, {})", hero.x, hero.y, next.x, next.y);

    hero += down;
    hero += down;
    std::println("после двух шагов вниз: ({}, {})", hero.x, hero.y);

    Position exit{1, 3};
    std::println("на выходе? {}", hero == exit);
    std::println("не на выходе? {}", hero != exit);   // != получили даром
}
