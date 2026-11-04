// std::map — словарь, упорядоченный по ключу.
#include <map>
#include <print>
#include <string>

int main() {
    std::map<std::string, int> prices{
        {"меч", 40},
        {"зелье", 15},
        {"карта", 60},
    };
    prices["щит"] = 35;                           // добавить
    prices["зелье"] = 12;                         // изменить

    for (const auto& [item, price] : prices) {    // обход — по алфавиту!
        std::println("{:<6} {:>3}", item, price);
    }
    std::println("есть лук? {}", prices.contains("лук"));
    if (auto it = prices.find("меч"); it != prices.end()) {
        std::println("меч стоит {}", it->second);
    }
    prices.erase("карта");
    std::println("товаров: {}", prices.size());
}
