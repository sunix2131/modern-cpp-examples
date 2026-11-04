// double сравнивается «частично»: NaN не больше, не меньше и не равен.
#include <cmath>
#include <compare>
#include <print>

void show(double a, double b) {
    std::partial_ordering r = a <=> b;
    if (r < 0) {
        std::println("{} меньше {}", a, b);
    } else if (r > 0) {
        std::println("{} больше {}", a, b);
    } else if (r == 0) {
        std::println("{} равно {}", a, b);
    } else {
        std::println("{} и {} несравнимы", a, b);    // std::partial_ordering::unordered
    }
}

int main() {
    double nan = std::nan("");
    show(1.5, 2.5);
    show(2.5, 2.5);
    show(1.5, nan);
}
