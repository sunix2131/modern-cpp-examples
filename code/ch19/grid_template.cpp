// Шаблон класса: сетка для чего угодно — клеток, флажков, чисел.
#include <print>
#include <vector>

template <typename T>
class Grid {
public:
    Grid(int width, int height, const T& fill)
        : width_{width}, height_{height}, cells_(static_cast<std::size_t>(width * height), fill) {}

    int width() const { return width_; }
    int height() const { return height_; }
    bool inside(int x, int y) const { return x >= 0 && x < width_ && y >= 0 && y < height_; }

    T& at(int x, int y) { return cells_[index(x, y)]; }
    const T& at(int x, int y) const { return cells_[index(x, y)]; }

private:
    std::size_t index(int x, int y) const { return static_cast<std::size_t>(y * width_ + x); }

    int width_;
    int height_;
    std::vector<T> cells_;                // строки подряд: (x, y) → y * width + x
};

int main() {
    Grid<char> map{5, 3, '.'};
    map.at(2, 1) = '@';
    Grid<int> danger{5, 3, 0};
    danger.at(3, 2) = 7;
    Grid<char> seen{5, 3, 'n'};          // 'y' — видели, 'n' — нет (почему не bool — см. ниже)
    seen.at(2, 1) = 'y';

    for (int y = 0; y < map.height(); ++y) {
        for (int x = 0; x < map.width(); ++x) {
            std::print("{}", seen.at(x, y) == 'y' ? map.at(x, y) : '?');
        }
        std::println("   опасность: {}", danger.at(3, y));
    }
}
