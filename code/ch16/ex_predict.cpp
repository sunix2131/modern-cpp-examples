// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <print>
#include <ranges>
#include <vector>

int main() {
    auto a = std::views::iota(1, 10)
        | std::views::filter([](int n) { return n % 3 != 0; })
        | std::views::transform([](int n) { return n * 2; })
        | std::views::drop(1)
        | std::views::take(3);
    for (int x : a) {
        std::print("{} ", x);
    }
    std::println();

    std::vector<int> v{4, 7, 1};
    auto r = v | std::views::reverse;
    v[0] = 9;
    for (int x : r) {
        std::print("{} ", x);
    }
    std::println();

    for (auto [i, x] : std::views::enumerate(v | std::views::drop(1))) {
        std::print("{}:{} ", i, x);
    }
    std::println();
}
