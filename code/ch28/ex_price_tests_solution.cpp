// Разбор цены из строки сохранения.
#include "mini_test/check.h"

#include <charconv>
#include <optional>
#include <string_view>

std::optional<int> parse_price(std::string_view text) {
    int value = 0;
    auto [rest, error] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (error != std::errc{} || rest != text.data() + text.size() || value < 0) {
        return std::nullopt;
    }
    return value;
}

TEST_CASE("обычные цены") {
    CHECK(parse_price("40") == 40);
    CHECK(parse_price("0") == 0);
}

TEST_CASE("мусор — не цена") {
    CHECK(!parse_price(""));
    CHECK(!parse_price("сорок"));
    CHECK(!parse_price("40 монет"));        // хвост после числа
    CHECK(!parse_price(" 40"));             // from_chars не пропускает пробелы
}

TEST_CASE("границы") {
    CHECK(!parse_price("-1"));              // отрицательной цены не бывает
    CHECK(parse_price("2147483647") == 2147483647);
    CHECK(!parse_price("2147483648"));      // не влезает в int
}

int main() {
    return mini_test::run_all();
}
