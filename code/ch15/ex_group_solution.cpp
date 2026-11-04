// Опись с группировкой одинаковых предметов.
#include <algorithm>
#include <functional>
#include <map>
#include <print>
#include <string>
#include <vector>

struct Item {
    std::string name;
    int price = 0;
};

struct Group {
    std::string name;
    int count = 0;
    int total = 0;
};

int main() {
    std::vector<Item> bag{{"Зелье лечения", 15}, {"Меч +1", 40}, {"Зелье лечения", 15}, {"Ухо гоблина", 5}};

    std::map<std::string, Group> groups;
    for (const Item& item : bag) {
        Group& g = groups[item.name];          // [] уместен: найти или создать
        g.name = item.name;
        g.count = g.count + 1;
        g.total = g.total + item.price;
    }
    std::vector<Group> lines;
    for (const auto& [name, g] : groups) {
        lines.push_back(g);
    }
    std::ranges::sort(lines, std::ranges::greater{}, &Group::total);
    for (const Group& g : lines) {
        if (g.count > 1) {
            std::println("  {} × {} — {}", g.name, g.count, g.total);
        } else {
            std::println("  {} — {}", g.name, g.total);
        }
    }
}
