// Имена печатаются мусором или программа падает.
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
    auto names = cheap_names(load_bag());
    for (const std::string& name : names) {
        std::print("{} ", name);
    }
    std::println();
}

// build: expect-sanitizer=address:stack-use-after-scope
