// Покупка с expected и перечислением ошибок.
#include <expected>
#include <map>
#include <print>
#include <string>
#include <string_view>

enum class BuyError { NoSuchItem, NotEnoughGold };

std::string_view describe(BuyError e) {
    switch (e) {
        case BuyError::NoSuchItem:    return "нет такого товара";
        case BuyError::NotEnoughGold: return "не хватает золота";
    }
    return "?";
}

const std::map<std::string, int> shop{{"меч", 40}, {"зелье", 15}};

[[nodiscard]] std::expected<int, BuyError> buy(int gold, const std::string& item) {
    auto it = shop.find(item);
    if (it == shop.end()) {
        return std::unexpected{BuyError::NoSuchItem};
    }
    if (it->second > gold) {
        return std::unexpected{BuyError::NotEnoughGold};
    }
    return gold - it->second;                     // сколько золота осталось
}

int main() {
    int gold = 50;
    for (const char* item : {"зелье", "лук", "меч", "зелье"}) {
        if (auto left = buy(gold, item)) {
            gold = *left;
            std::println("купили {}, осталось {}", item, gold);
        } else {
            std::println("{}: {}", item, describe(left.error()));
        }
    }
}
