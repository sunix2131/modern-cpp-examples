// Сколько стен вокруг клетки — через mdspan.
#include <mdspan>
#include <print>
#include <string_view>

using MapView = std::mdspan<const char, std::dextents<int, 2>>;

int walls_around(MapView map, int y, int x) {
    int count = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            int ny = y + dy, nx = x + dx;
            if (dy == 0 && dx == 0) {
                continue;                   // саму клетку не считаем
            }
            bool outside = ny < 0 || ny >= map.extent(0) || nx < 0 || nx >= map.extent(1);
            if (outside || map[ny, nx] == '#') {
                ++count;                    // за краем карты — тоже стена
            }
        }
    }
    return count;
}

int main() {
    constexpr std::string_view rows = "#####"
                                      "#..##"
                                      "#...#"
                                      "#####";
    MapView map{rows.data(), 4, 5};
    std::println("в (1,1): {}", walls_around(map, 1, 1));
    std::println("в (2,2): {}", walls_around(map, 2, 2));
    std::println("в (0,0): {}", walls_around(map, 0, 0));
}
