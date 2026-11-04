// Второй предмет почему-то безымянный.
#include <print>
#include <string>
#include <utility>

struct Item {
    std::string name;
};

template <typename T>
std::pair<Item, Item> make_twins(T&& name) {
    return {Item{std::forward<T>(name)}, Item{std::forward<T>(name)}};
}

int main() {
    auto [a, b] = make_twins(std::string{"зелье"});
    std::println("[{}] [{}]", a.name, b.name);
}
