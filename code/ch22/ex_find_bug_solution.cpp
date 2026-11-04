// forward — только при последнем использовании.
#include <print>
#include <string>
#include <utility>

struct Item {
    std::string name;
};

template <typename T>
std::pair<Item, Item> make_twins(T&& name) {
    Item first{name};                                  // первый раз — копия (смотрим)
    return {std::move(first), Item{std::forward<T>(name)}};   // последний раз — forward
}

int main() {
    auto [a, b] = make_twins(std::string{"зелье"});
    std::println("[{}] [{}]", a.name, b.name);
    std::string potion = "эликсир";
    auto [c, d] = make_twins(potion);
    std::println("[{}] [{}] и у нас: [{}]", c.name, d.name, potion);
}
