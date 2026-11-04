// const — «не меняется», constexpr — «известно ещё при сборке».
#include <print>

int main() {
    constexpr int max_lives = 3;            // известно при компиляции
    constexpr int board_cells = 8 * 8;      // и вычислено при компиляции
    static_assert(board_cells == 64);       // проверка тоже при компиляции

    int bonus = 2;                          // обычная переменная
    const int start_lives = max_lives + bonus;  // const: вычислено при запуске,
                                                // но дальше не меняется
    std::println("макс. жизней {}, клеток {}, на старте {}", max_lives, board_cells, start_lives);
}
