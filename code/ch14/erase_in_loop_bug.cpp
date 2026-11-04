// erase внутри цикла с ++it — и один сломанный предмет уцелел.
#include <print>
#include <string>
#include <vector>

struct Item {
    std::string name;
    bool broken = false;
};

int main() {
    std::vector<Item> bag{{"меч", false}, {"щит", true}, {"лук", true}};
    for (auto it = bag.begin(); it != bag.end(); ++it) {
        if (it->broken) {
            bag.erase(it);             // так нельзя: it недействителен, а ++it перепрыгнет
        }
    }
    for (const Item& item : bag) {
        std::print("{}{} ", item.name, item.broken ? " (сломан!)" : "");
    }
    std::println();
}
