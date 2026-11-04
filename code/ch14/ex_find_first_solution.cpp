// Свой поиск по паре итераторов.
#include <list>
#include <print>
#include <string>
#include <vector>

struct Item {
    std::string name;
    int price = 0;
};

// Вернёт итератор на первый предмет дороже limit или last, если такого нет.
std::vector<Item>::const_iterator find_expensive(std::vector<Item>::const_iterator first,
                                                 std::vector<Item>::const_iterator last,
                                                 int limit) {
    for (; first != last; ++first) {
        if (first->price > limit) {
            return first;
        }
    }
    return last;                                   // «не нашли» — это конец диапазона
}

int main() {
    const std::vector<Item> bag{{"хвост", 1}, {"зелье", 15}, {"меч", 40}, {"карта", 60}};

    auto it = find_expensive(bag.begin(), bag.end(), 20);
    if (it != bag.end()) {
        std::println("первый дороже 20: {} (позиция {})", it->name, it - bag.begin());
    }
    auto next = find_expensive(it + 1, bag.end(), 20);       // искать дальше — с it + 1
    std::println("следующий: {}", next != bag.end() ? next->name : "нет");
    auto none = find_expensive(bag.begin(), bag.end(), 100);
    std::println("дороже 100: {}", none == bag.end() ? "нет" : none->name);
}
