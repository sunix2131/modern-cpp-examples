// Строгая гарантия: либо все получилось, либо ничего не изменилось.
#include <print>
#include <stdexcept>
#include <string>
#include <vector>

struct Bag {
    std::vector<std::string> items;
    int gold = 0;
};

void check(const std::string& item) {
    if (item == "проклятый амулет") {
        throw std::runtime_error{"амулет нельзя взять"};
    }
}

// Базовая гарантия: при ошибке сумка цела, но уже наполовину изменена.
void take_all_basic(Bag& bag, const std::vector<std::string>& loot) {
    for (const auto& item : loot) {
        check(item);
        bag.items.push_back(item);
    }
    bag.gold = bag.gold + 10;
}

// Строгая гарантия: работаем с копией и меняем оригинал одним движением в конце.
void take_all_strong(Bag& bag, const std::vector<std::string>& loot) {
    Bag next = bag;
    for (const auto& item : loot) {
        check(item);
        next.items.push_back(item);
    }
    next.gold = next.gold + 10;
    bag = std::move(next);                        // перемещение не бросает
}

int main() {
    std::vector<std::string> loot{"меч", "щит", "проклятый амулет", "лук"};
    Bag a, b;
    try { take_all_basic(a, loot); } catch (const std::exception&) {}
    try { take_all_strong(b, loot); } catch (const std::exception&) {}
    std::println("базовая: предметов {}, золото {}", a.items.size(), a.gold);
    std::println("строгая: предметов {}, золото {}", b.items.size(), b.gold);
}
