// Нетиповые параметры шаблона: размер известен при компиляции.
#include <array>
#include <print>

template <typename T, int Width, int Height>
class FixedGrid {
public:
    static constexpr int size = Width * Height;

    T& at(int x, int y) { return cells_[static_cast<std::size_t>(y * Width + x)]; }
    int width() const { return Width; }

private:
    std::array<T, size> cells_{};          // никакой кучи: все внутри объекта
};

int main() {
    FixedGrid<char, 4, 2> room;
    room.at(1, 1) = '#';
    std::println("клеток {}, ширина {}, sizeof {}", FixedGrid<char, 4, 2>::size, room.width(), sizeof(room));
    std::println("sizeof FixedGrid<int, 10, 10> = {}", sizeof(FixedGrid<int, 10, 10>));
}
