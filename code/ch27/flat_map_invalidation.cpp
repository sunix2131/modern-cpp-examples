// Ловушка: вставка во flat_map сдвигает и переносит элементы — старые ссылки висят.
#include <flat_map>
#include <print>
#include <string>

int main() {
    std::flat_map<int, std::string> loot;
    loot[1] = "монета";
    std::string& coin = loot[1];            // ссылка внутрь вектора значений
    for (int i = 2; i < 50; ++i) {
        loot[i] = "камень";                 // вектор растёт и переезжает
    }
    std::println("{}", coin);               // coin смотрит в освобождённую память
}

// build: expect-sanitizer=address:heap-use-after-free
