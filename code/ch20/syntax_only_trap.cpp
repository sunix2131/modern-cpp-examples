// Концепт проверяет, что код компилируется, а не что он осмыслен.
#include <concepts>
#include <print>

template <typename T>
concept LessComparable = requires(const T& a, const T& b) {
    { a < b } -> std::convertible_to<bool>;
};

struct Coin {
    int value = 0;
    bool operator<(const Coin&) const { return true; }    // «меньше» всегда — бессмыслица
};

int main() {
    static_assert(LessComparable<Coin>);                   // концепт доволен
    Coin a{1}, b{2};
    std::println("a < b: {}, b < a: {}", a < b, b < a);    // и то и другое — правда?!
}
