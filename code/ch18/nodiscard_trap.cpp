// Результат с ошибкой проигнорирован — [[nodiscard]] предупреждает.
#include <expected>
#include <print>
#include <string>

[[nodiscard]] std::expected<int, std::string> spend(int gold, int price) {
    if (price > gold) {
        return std::unexpected{"не хватает золота"};
    }
    return gold - price;
}

int main() {
    spend(10, 40);                               // результат выброшен
    std::println("покупка, видимо, удалась?");
}

// build: expect-warning
