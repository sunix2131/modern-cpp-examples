// Правильное удаление в цикле: erase возвращает итератор на следующий.
#include <print>
#include <string>
#include <vector>

struct Item {
    std::string name;
    bool broken = false;
};

int main() {
    std::vector<Item> bag{{"меч", false}, {"щит", true}, {"лук", true}, {"зелье", false}};
    for (auto it = bag.begin(); it != bag.end();) {     // ++it в заголовке нет!
        if (it->broken) {
            std::println("выбрасываем: {}", it->name);
            it = bag.erase(it);                          // erase вернул следующий
        } else {
            ++it;
        }
    }
    for (const Item& item : bag) {
        std::print("{} ", item.name);
    }
    std::println("— осталось {}", bag.size());
}
