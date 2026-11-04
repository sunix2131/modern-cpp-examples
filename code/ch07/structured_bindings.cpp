// Структурные привязки (C++17): разобрать структуру на имена.
#include <print>

struct Position {
    int x = 0;
    int y = 0;
};

struct MoveResult {           // вернуть несколько значений — через структуру
    Position where;
    bool moved = false;
};

MoveResult try_step(Position from, int dx) {
    if (from.x + dx < 1) {
        return MoveResult{from, false};
    }
    return MoveResult{Position{from.x + dx, from.y}, true};
}

int main() {
    auto [where, moved] = try_step(Position{1, 1}, 1);
    auto [x, y] = where;
    std::println("сдвинулись: {}, теперь ({}, {})", moved, x, y);
}
