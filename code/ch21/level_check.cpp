// Проверка карты уровня при компиляции: ошибка в карте ломает сборку.
#include <array>
#include <print>
#include <string_view>

using LevelRows = std::array<std::string_view, 5>;

constexpr int count(const LevelRows& rows, char symbol) {
    int n = 0;
    for (std::string_view row : rows) {
        for (char c : row) {
            n = n + (c == symbol ? 1 : 0);
        }
    }
    return n;
}

constexpr bool walls_around(const LevelRows& rows) {
    for (char c : rows.front()) {
        if (c != '#') return false;
    }
    for (char c : rows.back()) {
        if (c != '#') return false;
    }
    return true;
}

constexpr LevelRows first_level = {
    "#########",
    "#   r! $#",
    "#  ###  ",
    "#  g   >#",
    "#########",
};

static_assert(count(first_level, '>') == 1, "на уровне должен быть ровно один выход");
static_assert(count(first_level, '$') == 1, "на уровне должен быть ровно один сундук");
static_assert(walls_around(first_level), "верхняя и нижняя строки — сплошная стена");

int main() {
    std::println("карта проверена при компиляции: выходов {}, монстров {}",
                 count(first_level, '>'), count(first_level, 'g') + count(first_level, 'r'));
}
