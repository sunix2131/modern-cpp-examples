// Свертка: accumulate (C++98) и ranges::fold_left (C++23).
#include <algorithm>
#include <numeric>
#include <print>
#include <string>
#include <vector>

struct Item {
    std::string name;
    int price = 0;
};

int main() {
    std::vector<Item> bag{{"хвост", 1}, {"зелье", 15}, {"меч", 40}};

    int total = std::accumulate(bag.begin(), bag.end(), 0,
                                [](int sum, const Item& item) { return sum + item.price; });
    std::println("стоимость сумки: {}", total);

    std::string names = std::ranges::fold_left(bag, std::string{"сумка:"},
                                               [](std::string acc, const Item& item) {
                                                   return acc + " " + item.name;
                                               });
    std::println("{}", names);
}
