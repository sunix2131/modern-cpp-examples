// std::erase_if (C++20): удалить все подходящие одной строкой.
#include <map>
#include <print>
#include <string>
#include <vector>

struct Item {
    std::string name;
    bool broken = false;
};

bool is_broken(const Item& item) {
    return item.broken;
}

bool is_cheap(const std::pair<const std::string, int>& entry) {
    return entry.second < 10;
}

int main() {
    std::vector<Item> bag{{"меч", false}, {"щит", true}, {"лук", true}, {"зелье", false}};
    auto removed = std::erase_if(bag, is_broken);          // функция-условие
    std::println("выброшено {}, осталось {}", removed, bag.size());

    std::map<std::string, int> prices{{"меч", 40}, {"хвост", 1}, {"зелье", 15}, {"камень", 2}};
    std::erase_if(prices, is_cheap);                       // и для map тоже
    for (const auto& [name, price] : prices) {
        std::print("{}:{} ", name, price);
    }
    std::println();
}
