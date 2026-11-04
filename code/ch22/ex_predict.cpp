// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <print>

template <typename... Ts>
int left_minus(Ts... values) {
    return (... - values);
}

template <typename... Ts>
int right_minus(Ts... values) {
    return (values - ...);
}

template <typename... Ts>
void each(Ts... values) {
    ((std::print("{}{} ", values, sizeof...(Ts))), ...);
    std::println();
}

int main() {
    std::println("{} {}", left_minus(10, 3, 2), right_minus(10, 3, 2));
    std::println("{}", left_minus(7));
    each('a', 'b');
    each(1, 2, 3);
}
