// Конвейер: отфильтровать, преобразовать, взять первые — как одно предложение.
#include <print>
#include <ranges>
#include <string>
#include <vector>

struct Item {
    std::string name;
    int price = 0;
};

int main() {
    std::vector<Item> bag{{"хвост", 1}, {"меч", 40}, {"зелье", 15}, {"карта", 60}, {"камень", 2}};

    auto expensive_names = bag
        | std::views::filter([](const Item& item) { return item.price >= 10; })
        | std::views::transform([](const Item& item) { return item.name; })
        | std::views::take(2);

    for (const std::string& name : expensive_names) {
        std::print("{} ", name);
    }
    std::println();
}
