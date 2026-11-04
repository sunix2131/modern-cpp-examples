// Любой диапазон предметов с ценой.
#include <concepts>
#include <list>
#include <print>
#include <ranges>
#include <string>
#include <vector>

template <typename R>
concept PricedRange = std::ranges::range<R> &&
    requires(const std::ranges::range_value_t<R>& item) {
        { item.price } -> std::convertible_to<int>;
    };

int total_price(const PricedRange auto& items) {
    int sum = 0;
    for (const auto& item : items) {
        sum = sum + item.price;
    }
    return sum;
}

struct Item {
    std::string name;
    int price = 0;
};

struct Gem {
    int price = 0;
    char color = 'r';
};

int main() {
    std::vector<Item> bag{{"меч", 40}, {"зелье", 15}};
    std::list<Gem> pouch{{100, 'r'}, {250, 'b'}};
    std::println("{} {}", total_price(bag), total_price(pouch));
    static_assert(PricedRange<std::vector<Item>>);
    static_assert(!PricedRange<std::vector<int>>);       // у int нет поля price
    static_assert(!PricedRange<Item>);                    // один предмет — не диапазон
}
