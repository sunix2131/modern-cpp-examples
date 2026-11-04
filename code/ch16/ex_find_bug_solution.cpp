// Контейнер должен жить дольше окна.
#include <print>
#include <ranges>
#include <string>
#include <vector>

struct Item {
    std::string name;
    int price = 0;
};

std::vector<Item> load_bag() {
    return {{"хвост", 1}, {"меч", 40}, {"камень", 2}};
}

auto cheap_names(const std::vector<Item>& bag) {
    return bag
        | std::views::filter([](const Item& item) { return item.price < 10; })
        | std::views::transform([](const Item& item) { return item.name; });
}

int main() {
    std::vector<Item> bag = load_bag();          // 1) контейнер в переменной…
    for (const std::string& name : cheap_names(bag)) {
        std::print("{} ", name);
    }
    std::println();

    auto owned = cheap_names(load_bag()) | std::ranges::to<std::vector>();   // 2) …или сразу копия
    std::println("{}", owned.size());
}
