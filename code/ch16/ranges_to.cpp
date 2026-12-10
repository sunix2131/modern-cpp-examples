// C++23: ranges::to — собрать результат конвейера в контейнер.
#include <map>
#include <print>
#include <ranges>
#include <string>
#include <vector>

struct Item {
    std::string name;
    int price = 0;
};

int main() {
    std::vector<Item> bag{{"хвост", 1}, {"меч", 40}, {"зелье", 15}};

    auto names = bag
        | std::views::transform([](const Item& item) { return item.name; })
        | std::ranges::to<std::vector>();                    // view → настоящий vector
    names.push_back("камень");                               // теперь это обычный контейнер
    std::println("имен: {}, последнее: {}", names.size(), names.back());

    auto price_of = bag
        | std::views::transform([](const Item& item) { return std::pair{item.name, item.price}; })
        | std::ranges::to<std::map<std::string, int>>();     // а можно и в map
    std::println("меч стоит {}", price_of.at("меч"));
}
