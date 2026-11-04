// Хлам «выброшен», а сумка не похудела.
#include <algorithm>
#include <print>
#include <string>
#include <vector>

struct Item {
    std::string name;
    int price = 0;
};

int main() {
    std::vector<Item> bag{{"хвост", 1}, {"меч", 40}, {"камень", 2}, {"зелье", 15}};
    std::remove_if(bag.begin(), bag.end(), [](const Item& item) { return item.price < 3; });
    std::println("предметов: {}", bag.size());
    for (const Item& item : bag) {
        std::print("{} ", item.name);
    }
    std::println();
}

// build: expect-warning
