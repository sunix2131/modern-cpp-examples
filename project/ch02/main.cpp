// Сквозной проект «Подземелье», состояние после главы 2:
// у героя появились характеристики — переменные разных типов.
#include <cstdint>
#include <print>

int main() {
    constexpr int max_hp = 10;          // известно при сборке и не меняется
    constexpr int map_width = 9;
    constexpr int map_height = 5;

    int hp = max_hp;                    // здоровье меняется по ходу игры
    std::int64_t gold = 0;              // золота может стать очень много
    double speed = 1.0;                 // множитель скорости героя
    bool has_key = false;
    char hero = '@';

    std::println("Карта {}×{}, клеток: {}", map_width, map_height, map_width * map_height);
    std::println("{}  HP {}/{}  золото {}  скорость {}  ключ: {}", hero, hp, max_hp, gold, speed, has_key);

    // Пара событий «вручную» — ходить по карте научимся в главе 3.
    gold = gold + 25;                   // нашли сундук
    hp = hp - 3;                        // гоблин укусил
    has_key = true;                     // ключ был в сундуке
    speed = speed * 0.5;                // ранен — двигаемся медленнее

    std::println("{}  HP {}/{}  золото {}  скорость {}  ключ: {}", hero, hp, max_hp, gold, speed, has_key);
}
