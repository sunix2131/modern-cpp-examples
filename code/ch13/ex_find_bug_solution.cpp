// Читаем из const map без [].
#include <map>
#include <print>
#include <string>

int price_of(const std::map<std::string, int>& prices, const std::string& item) {
    if (auto it = prices.find(item); it != prices.end()) {
        return it->second;
    }
    return 0;                                   // нет такого товара
}

int main() {
    std::map<std::string, int> prices{{"меч", 40}, {"щит", 35}};
    std::println("{} {}", price_of(prices, "меч"), price_of(prices, "лук"));
    std::println("товаров по-прежнему {}", prices.size());
}
