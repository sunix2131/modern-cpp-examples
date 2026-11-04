// Код ошибки в возвращаемом значении легко не заметить.
#include <print>
#include <string>

// Вернёт цену предмета или -1, если такого нет.
int price_of(const std::string& item) {
    if (item == "меч") {
        return 40;
    }
    if (item == "зелье") {
        return 15;
    }
    return -1;                              // «ошибка» — тоже число
}

int main() {
    int gold = 100;
    gold = gold - price_of("меч");
    gold = gold - price_of("лук");          // забыли проверить: -(-1) — золота прибавилось!
    std::println("осталось золота: {}", gold);
}
