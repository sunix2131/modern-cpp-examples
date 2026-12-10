// Исключения: бросить в глубине, поймать там, где знают, что делать.
#include <print>
#include <stdexcept>
#include <string>

int price_of(const std::string& item) {
    if (item == "меч") {
        return 40;
    }
    throw std::invalid_argument{"нет такого товара: " + item};
}

int buy(int gold, const std::string& item) {
    int price = price_of(item);                 // если бросили — сюда не вернемся
    if (price > gold) {
        throw std::runtime_error{"не хватает золота"};
    }
    return gold - price;
}

int main() {
    for (const char* item : {"меч", "лук", "меч"}) {
        try {
            int left = buy(50, item);
            std::println("купили {}, осталось {}", item, left);
        } catch (const std::invalid_argument& e) {      // самый точный — первым
            std::println("ошибка в запросе: {}", e.what());
        } catch (const std::exception& e) {             // все остальные стандартные
            std::println("не вышло: {}", e.what());
        }
    }
    try {
        buy(10, "меч");
    } catch (const std::exception& e) {
        std::println("не вышло: {}", e.what());
    }
}
