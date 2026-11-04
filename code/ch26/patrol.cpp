// Маршрут патруля: «закладка» руками против генератора.
#include <generator>
#include <print>
#include <ranges>

struct Offset {
    int dx = 0;
    int dy = 0;
};

// Способ 1: автомат состояний — помним, на каком мы отрезке и сколько прошли.
class PatrolState {
public:
    Offset next() {
        Offset d = leg_ == 0 ? Offset{1, 0} : leg_ == 1 ? Offset{0, 1} : leg_ == 2 ? Offset{-1, 0} : Offset{0, -1};
        if (++done_ == length(leg_)) {      // отрезок пройден — следующий
            done_ = 0;
            leg_ = (leg_ + 1) % 4;
        }
        return d;
    }

private:
    static int length(int leg) { return leg % 2 == 0 ? 2 : 1; }   // 2 вправо, 1 вниз, 2 влево, 1 вверх
    int leg_ = 0;                           // номер отрезка
    int done_ = 0;                          // сколько шагов на нём сделано
};

// Способ 2: генератор — маршрут читается как обычный цикл.
std::generator<Offset> patrol() {
    while (true) {
        for (int i = 0; i < 2; ++i) co_yield {1, 0};    // 2 вправо
        co_yield {0, 1};                                // 1 вниз
        for (int i = 0; i < 2; ++i) co_yield {-1, 0};   // 2 влево
        co_yield {0, -1};                               // 1 вверх
    }
}

int main() {
    PatrolState state;
    int x = 3, y = 3;
    std::print("автомат:  ");
    for (int turn = 0; turn < 8; ++turn) {
        Offset d = state.next();
        x += d.dx;
        y += d.dy;
        std::print(" ({},{})", x, y);
    }
    std::println();

    x = 3;
    y = 3;
    std::print("генератор:");
    for (Offset d : patrol() | std::views::take(8)) {
        x += d.dx;
        y += d.dy;
        std::print(" ({},{})", x, y);
    }
    std::println();
}
