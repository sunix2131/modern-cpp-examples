// std::optional — коробка, в которой может ничего не быть.
#include <optional>
#include <print>
#include <string>
#include <vector>

struct Item {
    std::string name;
    int price = 0;
};

std::optional<Item> find_item(const std::vector<Item>& bag, const std::string& name) {
    for (const Item& item : bag) {
        if (item.name == name) {
            return item;                         // коробка с предметом
        }
    }
    return std::nullopt;                         // пустая коробка
}

int main() {
    std::vector<Item> bag{{"меч", 40}, {"зелье", 15}};

    if (auto sword = find_item(bag, "меч")) {    // в условии: есть ли что-то?
        std::println("нашли {} за {}", sword->name, sword->price);
    }
    auto bow = find_item(bag, "лук");
    std::println("лук есть? {}", bow.has_value());
    std::println("цена лука: {}", bow.value_or(Item{"нет", 0}).price);

    std::optional<int> bonus;                    // по умолчанию пусто
    bonus = 5;
    std::println("бонус {}", *bonus);
    bonus.reset();
    std::println("бонус после reset: {}", bonus ? "есть" : "нет");
}
