// operator[] с несколькими аргументами (C++23): grid[x, y] вместо grid.at(x, y).
#include <print>
#include <vector>

class Board {
public:
    Board(int width, int height) : width_{width}, cells_(static_cast<std::size_t>(width * height), '.') {}

    char& operator[](int x, int y) {        // до C++23 [] мог принимать только один аргумент
        return cells_[static_cast<std::size_t>(y * width_ + x)];
    }

private:
    int width_;
    std::vector<char> cells_;
};

int main() {
    Board board{3, 2};
    board[2, 1] = 'r';
    board[0, 0] = '@';
    std::println("{}{}{}", board[0, 0], board[1, 0], board[2, 0]);
    std::println("{}{}{}", board[0, 1], board[1, 1], board[2, 1]);
}
