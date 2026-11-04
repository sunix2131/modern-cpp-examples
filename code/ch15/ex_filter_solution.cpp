// Фабрика условий возвращает лямбду.
#include <algorithm>
#include <print>
#include <string>
#include <vector>

struct Item {
    std::string name;
    int price = 0;
};

auto cheaper_than(int limit) {
    return [limit](const Item& item) { return item.price < limit; };   // limit — копия
}

auto named(std::string name) {
    return [name = std::move(name)](const Item& item) { return item.name == name; };
}

int main() {
    std::vector<Item> bag{{"хвост", 1}, {"меч", 40}, {"камень", 2}, {"зелье", 15}};
    std::println("дешевле 10: {}", std::ranges::count_if(bag, cheaper_than(10)));
    std::println("дешевле 20: {}", std::ranges::count_if(bag, cheaper_than(20)));
    std::println("есть меч? {}", std::ranges::any_of(bag, named("меч")));

    std::erase_if(bag, cheaper_than(10));
    for (const Item& item : bag) {
        std::print("{} ", item.name);
    }
    std::println();
}
