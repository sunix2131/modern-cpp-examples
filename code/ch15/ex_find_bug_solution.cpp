// remove_if + erase или просто erase_if.
#include <algorithm>
#include <print>
#include <string>
#include <vector>

struct Item {
    std::string name;
    int price = 0;
};

bool is_junk(const Item& item) { return item.price < 3; }

int main() {
    std::vector<Item> bag{{"хвост", 1}, {"меч", 40}, {"камень", 2}, {"зелье", 15}};
    auto junk_begin = std::remove_if(bag.begin(), bag.end(), is_junk);   // старое заклинание…
    bag.erase(junk_begin, bag.end());                                     // …из двух частей
    std::println("предметов: {}", bag.size());

    std::vector<Item> chest{{"хвост", 1}, {"меч", 40}, {"камень", 2}, {"зелье", 15}};
    std::erase_if(chest, is_junk);                                        // C++20: одной строкой
    for (const Item& item : chest) {
        std::print("{} ", item.name);
    }
    std::println();
}
