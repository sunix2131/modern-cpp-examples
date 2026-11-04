// Проект с командой h и поражением при hp <= 0.
#include <array>
#include <iostream>
#include <print>
#include <string_view>

// Карта уровня. std::array и std::string_view — готовые инструменты стандартной
// библиотеки; подробно разберём их в главах 13 и 17. Пока: это 5 строк текста.
constexpr std::array<std::string_view, 5> level = {
    "#########",
    "#   .  $#",
    "#  ###  #",
    "#  g   >#",
    "#########",
};

char cell_at(int x, int y) {
    return level[y][x];
}

bool is_wall(int x, int y) {
    return cell_at(x, y) == '#';
}

void draw(int hero_x, int hero_y, int hp, int gold, bool chest_open) {
    for (int y = 0; y < static_cast<int>(level.size()); ++y) {
        for (int x = 0; x < static_cast<int>(level[y].size()); ++x) {
            char c = cell_at(x, y);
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

int main() {
    int hero_x = 1;
    int hero_y = 1;
    int hp = 10;
    int gold = 0;
    bool chest_open = false;

    while (true) {
        draw(hero_x, hero_y, hp, gold, chest_open);
        std::print("Ход (w/a/s/d, q — выход): ");
        char command = 'q';
        if (!(std::cin >> command)) {            // ввод кончился — выходим
            command = 'q';
        }
        std::println("{}", command);

        int new_x = hero_x;
        int new_y = hero_y;
        switch (command) {
            case 'w': new_y = new_y - 1; break;
            case 's': new_y = new_y + 1; break;
            case 'a': new_x = new_x - 1; break;
            case 'd': new_x = new_x + 1; break;
            case 'q': std::println("До встречи!"); return 0;
            case 'h':
                std::println("w/a/s/d — ходить, h — помощь, q — выход");
                continue;                        // ход не тратится
            default:  std::println("Не понимаю '{}'", command); continue;
        }

        if (is_wall(new_x, new_y)) {
            std::println("Бум! Там стена.");
            continue;
        }
        hero_x = new_x;
        hero_y = new_y;

        char here = cell_at(hero_x, hero_y);
        if (here == '$' && !chest_open) {
            chest_open = true;
            gold = gold + 25;
            std::println("Сундук! +25 золота.");
        } else if (here == 'g') {
            hp = hp - 3;
            std::println("Гоблин кусается! -3 HP.");
            if (hp <= 0) {
                std::println("Герой пал. Игра окончена.");
                return 0;
            }
        } else if (here == '>') {
            std::println("Выход найден! Золота собрано: {}.", gold);
            return 0;
        }
    }
}

// build: stdin=input.txt
