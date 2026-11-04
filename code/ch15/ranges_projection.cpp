// std::ranges: контейнер целиком и проекции вместо лямбд-сравнений.
#include <algorithm>
#include <print>
#include <string>
#include <vector>

struct Item {
    std::string name;
    int price = 0;
};

int main() {
    std::vector<Item> bag{{"хвост", 1}, {"зелье", 15}, {"меч", 40}, {"камень", 2}};

    std::ranges::sort(bag, {}, &Item::price);                 // сортировать по цене
    for (const Item& item : bag) {
        std::print("{}:{} ", item.name, item.price);
    }
    std::println();

    std::ranges::sort(bag, std::ranges::greater{}, &Item::name);   // по имени, с конца алфавита
    std::println("первый по имени с конца: {}", bag.front().name);

    auto richest = std::ranges::max_element(bag, {}, &Item::price);
    std::println("самый дорогой: {}", richest->name);
    std::println("есть меч? {}", std::ranges::contains(bag, "меч", &Item::name));
    auto it = std::ranges::find(bag, 15, &Item::price);
    std::println("за 15 монет: {}", it->name);
}
