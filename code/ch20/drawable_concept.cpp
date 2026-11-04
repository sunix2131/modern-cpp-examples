// Свой концепт: «умеет рисоваться» — есть position() и symbol().
#include <concepts>
#include <print>
#include <string>

struct Position {
    int x = 0;
    int y = 0;
};

template <typename T>
concept Drawable = requires(const T& thing) {
    { thing.position() } -> std::same_as<Position>;          // есть position(), и это Position
    { thing.symbol() } -> std::convertible_to<char>;          // есть symbol(), похожий на char
};

struct Goblin {
    Position position() const { return {3, 3}; }
    char symbol() const { return 'g'; }
};

struct Chest {
    Position where;
    Position position() const { return where; }
    char symbol() const { return '$'; }
};

struct Sound {                                                 // не рисуется: позиции нет
    std::string text;
};

void draw(const Drawable auto& thing) {
    auto [x, y] = thing.position();
    std::println("'{}' в ({}, {})", thing.symbol(), x, y);
}

int main() {
    draw(Goblin{});
    draw(Chest{{7, 1}});
    static_assert(Drawable<Goblin>);
    static_assert(!Drawable<Sound>);
    std::println("Sound рисуется? {}", Drawable<Sound>);
}
