// Захват: что лямбда «запоминает» из окружающего кода.
#include <algorithm>
#include <print>
#include <vector>

int main() {
    std::vector<int> prices{1, 15, 40, 2, 60};
    int budget = 20;

    // [budget] — копия: лямбда помнит значение на момент создания
    auto affordable = [budget](int p) { return p <= budget; };
    std::println("по карману: {}", std::count_if(prices.begin(), prices.end(), affordable));

    budget = 100;                                              // копию это не меняет
    std::println("по карману (старая копия): {}", std::count_if(prices.begin(), prices.end(), affordable));

    // [&total] — ссылка: лямбда меняет настоящую переменную
    int total = 0;
    std::for_each(prices.begin(), prices.end(), [&total](int p) { total = total + p; });
    std::println("всего: {}", total);

    // [discount = budget / 10] — захват с инициализацией (C++14)
    auto with_discount = [discount = budget / 10](int p) { return p - discount; };
    std::println("меч со скидкой: {}", with_discount(40));
}
