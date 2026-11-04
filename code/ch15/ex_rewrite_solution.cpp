// Самый дорогой из доступных.
#include <algorithm>
#include <iterator>
#include <print>
#include <string>
#include <vector>

struct Item {
    std::string name;
    int price = 0;
};

int main() {
    std::vector<Item> bag{{"хвост", 1}, {"меч", 40}, {"карта", 60}, {"зелье", 15}};

    std::vector<Item> affordable;
    std::ranges::copy_if(bag, std::back_inserter(affordable),
                         [](const Item& item) { return item.price < 50; });   // отфильтровать
    auto best = std::ranges::max_element(affordable, {}, &Item::price);       // найти максимум
    if (best != affordable.end()) {
        std::println("лучшее до 50 монет: {} ({})", best->name, best->price);
    }
}
