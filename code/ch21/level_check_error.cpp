// Опечатка в карте — и программа не собирается.
#include <array>
#include <string_view>

using LevelRows = std::array<std::string_view, 3>;

constexpr int count(const LevelRows& rows, char symbol) {
    int n = 0;
    for (std::string_view row : rows) {
        for (char c : row) {
            n = n + (c == symbol ? 1 : 0);
        }
    }
    return n;
}

constexpr LevelRows broken = {
    "#####",
    "#> >#",                                  // два выхода
    "#####",
};

static_assert(count(broken, '>') == 1, "на уровне должен быть ровно один выход");

int main() {}

// build: expect-error
