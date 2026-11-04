// std::mdspan — двумерное окно на одномерный vector. Данные не копируются.
#include <mdspan>
#include <print>
#include <string_view>
#include <vector>

int main() {
    constexpr int width = 7, height = 3;
    std::vector<char> cells(width * height, '.');           // карта в одну строку подряд

    std::mdspan<char, std::dextents<int, 2>> map{cells.data(), height, width};   // смотрим как на таблицу
    for (int x = 0; x < width; ++x) {
        map[0, x] = '#';                                     // верхняя стена: [строка, столбец]
        map[height - 1, x] = '#';
    }
    map[1, 3] = 'g';

    for (int y = 0; y < map.extent(0); ++y) {
        for (int x = 0; x < map.extent(1); ++x) {
            std::print("{}", map[y, x]);
        }
        std::println();
    }
    std::println("в векторе: {}", std::string_view{cells.data(), cells.size()});
}
