// Сквозной проект «Подземелье», состояние после главы 5:
// карта может быть «дырявой», поэтому любое чтение клетки проверяет границы.
#include <array>
#include <iostream>
#include <print>
#include <string_view>

using Level = std::array<std::string_view, 5>;   // короткое имя для типа карты

// В правой стене второй строки — пролом: строка короче остальных.
constexpr Level first_level = {
    "#########",
    "#   .  $#",
    "#  ###  ",
    "#  g   >#",
    "#########",
};

// Лежит ли клетка внутри карты? Строки могут быть разной длины.
bool is_inside(const Level& level, int x, int y) {
    return y >= 0 && y < static_cast<int>(level.size()) &&
           x >= 0 && x < static_cast<int>(level[y].size());
}

// Все, что за пределами карты, считаем стеной — так герой не «выпадет» в чужую память.
char cell_at(const Level& level, int x, int y) {
    if (!is_inside(level, x, y)) {
        return '#';
    }
    return level[y][x];
}

void draw(const Level& level, int hero_x, int hero_y, int hp, int gold, bool chest_open) {
    for (int y = 0; y < static_cast<int>(level.size()); ++y) {
        for (int x = 0; x < static_cast<int>(level[y].size()); ++x) {
            char c = cell_at(level, x, y);
            if (x == hero_x && y == hero_y) {
                c = '@';
            } else if (c == '$' && chest_open) {
                c = ' ';
            }
            std::print("{}", c);
        }
        std::println();
    }
    std::println("HP {}  золото {}", hp, gold);
}

// Двигает героя, если там не стена. x и y — in-out параметры: читаем и меняем.
// Возвращает true, если шаг удался.
bool try_move(const Level& level, int& x, int& y, char command) {
    int new_x = x;
    int new_y = y;
    switch (command) {
        case 'w': new_y = new_y - 1; break;
        case 's': new_y = new_y + 1; break;
        case 'a': new_x = new_x - 1; break;
        case 'd': new_x = new_x + 1; break;
        default: return false;
    }
    if (cell_at(level, new_x, new_y) == '#') {
        std::println("Бум! Там стена.");
        return false;
    }
    x = new_x;
    y = new_y;
    return true;
}

// Что случилось на клетке. Возвращает true, если игра окончена.
bool visit_cell(const Level& level, int x, int y, int& hp, int& gold, bool& chest_open) {
    char here = cell_at(level, x, y);
    if (here == '$' && !chest_open) {
        chest_open = true;
        gold = gold + 25;
        std::println("Сундук! +25 золота.");
    } else if (here == 'g') {
        hp = hp - 3;
        std::println("Гоблин кусается! -3 HP.");
        if (hp <= 0) {
            std::println("Герой пал.");
            return true;
        }
    } else if (here == '>') {
        std::println("Выход найден! Золота собрано: {}.", gold);
        return true;
    }
    return false;
}

int main() {
    const Level& level = first_level;
    int hero_x = 1;
    int hero_y = 1;
    int hp = 10;
    int gold = 0;
    bool chest_open = false;

    while (true) {
        draw(level, hero_x, hero_y, hp, gold, chest_open);
        std::print("Ход (w/a/s/d, q — выход): ");
        char command = 'q';
        if (!(std::cin >> command) || command == 'q') {
            std::println("До встречи!");
            return 0;
        }
        std::println("{}", command);
        if (try_move(level, hero_x, hero_y, command) &&
            visit_cell(level, hero_x, hero_y, hp, gold, chest_open)) {
            return 0;
        }
    }
}
