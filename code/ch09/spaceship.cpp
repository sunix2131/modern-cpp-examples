// Свой <=>: сначала редкость, потом имя.
#include <compare>
#include <print>
#include <string>

enum class Rarity { Common, Rare, Legendary };     // порядок объявления — порядок ценности

struct Item {
    std::string name;
    Rarity rarity = Rarity::Common;

    std::strong_ordering operator<=>(const Item& other) const {
        if (auto cmp = rarity <=> other.rarity; cmp != 0) {
            return cmp;                               // редкость решила — дальше не смотрим
        }
        return name <=> other.name;                   // при равной редкости — по алфавиту
    }
    bool operator==(const Item& other) const = default;   // == отдельно: <=> его не даёт
};

int main() {
    Item stick{"Палка", Rarity::Common};
    Item axe{"Топор", Rarity::Rare};
    Item bow{"Лук", Rarity::Rare};
    Item crown{"Корона", Rarity::Legendary};

    std::println("палка < топор: {}", stick < axe);
    std::println("лук < топор:   {}", bow < axe);
    std::println("корона > топор: {}", crown > axe);
    std::println("лук == лук:    {}", bow == Item{"Лук", Rarity::Rare});
}
