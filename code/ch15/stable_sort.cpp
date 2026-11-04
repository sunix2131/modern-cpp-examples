// stable_sort сохраняет порядок равных элементов.
#include <algorithm>
#include <print>
#include <string>
#include <vector>

struct Item {
    std::string name;
    int price = 0;
};

int main() {
    std::vector<Item> bag{{"меч", 40}, {"хвост", 1}, {"щит", 40}, {"камень", 1}, {"лук", 40}};
    std::ranges::stable_sort(bag, {}, &Item::price);        // по цене; при равенстве — как было
    for (const Item& item : bag) {
        std::print("{}:{} ", item.name, item.price);
    }
    std::println();
}
