// std::flat_map — словарь на двух отсортированных векторах вместо дерева.
#include <flat_map>
#include <print>
#include <string>

int main() {
    std::flat_map<std::string, int> prices;
    prices["меч"] = 40;
    prices["зелье"] = 15;
    prices.insert({"карта", 60});
    prices.try_emplace("хвост", 1);

    for (const auto& [name, price] : prices) {          // по порядку ключей, как у map
        std::println("{:<6} {:>3}", name, price);
    }
    std::println("ключи:    {}", prices.keys());        // два отдельных вектора
    std::println("значения: {}", prices.values());
    std::println("есть ли щит: {}", prices.contains("щит"));
}
