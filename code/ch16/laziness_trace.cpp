// Ленивость: view ничего не делает, пока его не попросят.
#include <print>
#include <ranges>
#include <vector>

int main() {
    std::vector<int> hp{3, 8, 1, 9, 6};

    auto pipeline = hp
        | std::views::filter([](int x) { std::println("  filter({})", x); return x > 2; })
        | std::views::transform([](int x) { std::println("  transform({})", x); return x * 10; })
        | std::views::take(2);

    std::println("конвейер собран — и ни одного вызова");
    for (int value : pipeline) {
        std::println("получили {}", value);
    }
}
