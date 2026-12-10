// struct собирает связанные данные в один тип.
#include <print>

struct Position {
    int x = 0;     // значение по умолчанию для поля
    int y = 0;
};

int main() {
    Position hero{1, 2};               // агрегатная инициализация: x = 1, y = 2
    Position chest{};                  // все по умолчанию: (0, 0)
    std::println("герой ({}, {}), сундук ({}, {})", hero.x, hero.y, chest.x, chest.y);
}
