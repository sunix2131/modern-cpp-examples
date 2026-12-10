// std::vector<bool> — особая специализация, ссылку на bool не дает.
#include <vector>

template <typename T>
class Grid {
public:
    Grid(int width, int height, const T& fill) : width_{width}, cells_(static_cast<std::size_t>(width * height), fill) {}
    T& at(int x, int y) { return cells_[static_cast<std::size_t>(y * width_ + x)]; }
private:
    int width_;
    std::vector<T> cells_;
};

int main() {
    Grid<bool> seen{5, 3, false};
    seen.at(2, 1) = true;          // vector<bool>::operator[] возвращает не bool&
}

// build: expect-error
