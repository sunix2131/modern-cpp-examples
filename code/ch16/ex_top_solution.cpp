// N самых дорогих — конвейер + сортировка.
#include <algorithm>
#include <functional>
#include <print>
#include <ranges>
#include <string>
#include <vector>

struct Item {
    std::string name;
    int price = 0;
};

std::vector<std::string> top_names(const std::vector<Item>& bag, int n) {
    std::vector<Item> sorted = bag;                                  // сортировать view нельзя —
    std::ranges::sort(sorted, std::ranges::greater{}, &Item::price); // нужен настоящий контейнер
    return sorted
        | std::views::take(n)
        | std::views::transform(&Item::name)                         // проекция как функция
        | std::ranges::to<std::vector>();
}

int main() {
    std::vector<Item> bag{{"хвост", 1}, {"меч", 40}, {"зелье", 15}, {"карта", 60}};
    for (const auto& name : top_names(bag, 2)) {
        std::print("{} ", name);
    }
    std::println();
    std::println("{}", top_names(bag, 10).size());                  // take не выходит за край
}
