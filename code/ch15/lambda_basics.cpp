// Лямбда — функция, написанная прямо на месте.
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

    auto is_cheap = [](const Item& item) { return item.price < 10; };   // лямбда в переменной
    std::println("дешёвых: {}", std::count_if(bag.begin(), bag.end(), is_cheap));

    auto it = std::find_if(bag.begin(), bag.end(),
                           [](const Item& item) { return item.name == "меч"; });   // прямо в вызове
    std::println("нашли: {} за {}", it->name, it->price);

    std::sort(bag.begin(), bag.end(), [](const Item& a, const Item& b) {
        return a.price > b.price;                       // своё правило: дорогие вперёд
    });
    for (const Item& item : bag) {
        std::print("{}:{} ", item.name, item.price);
    }
    std::println();
}
