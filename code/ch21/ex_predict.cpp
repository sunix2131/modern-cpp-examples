// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <concepts>
#include <print>
#include <string>

constexpr int steps(int n) {
    int count = 0;
    while (n != 1) {
        n = (n % 2 == 0) ? n / 2 : 3 * n + 1;
        count = count + 1;
    }
    return count;
}

template <typename T>
constexpr int weight() {
    if constexpr (std::integral<T>) {
        return 1;
    } else if constexpr (sizeof(T) > 8) {
        return 3;
    } else {
        return 2;
    }
}

constexpr int answer = steps(6);
static_assert(answer == 8);

int main() {
    std::println("{} {}", answer, steps(1));
    std::println("{} {} {} {}", weight<char>(), weight<double>(), weight<std::string>(), weight<bool>());
}
