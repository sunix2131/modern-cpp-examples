// Зажать значение в отрезок.
#include <print>

int clamp_hp(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int main() {
    std::println("{} {} {}", clamp_hp(-3, 0, 10), clamp_hp(5, 0, 10), clamp_hp(42, 0, 10));
}
