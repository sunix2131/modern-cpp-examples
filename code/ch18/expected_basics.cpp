// std::expected (C++23): либо значение, либо причина неудачи.
#include <charconv>
#include <expected>
#include <print>
#include <string>
#include <string_view>

std::expected<int, std::string> parse_hp(std::string_view text) {
    int value = 0;
    auto [rest, error] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (error != std::errc{} || rest != text.data() + text.size()) {
        return std::unexpected{"не число: «" + std::string{text} + "»"};
    }
    if (value < 0 || value > 10) {
        return std::unexpected{"здоровье вне 0..10: " + std::to_string(value)};
    }
    return value;
}

int main() {
    for (std::string_view text : {"7", "семь", "42"}) {
        auto hp = parse_hp(text);
        if (hp) {
            std::println("[{}] → {}", text, *hp);
        } else {
            std::println("[{}] → ошибка: {}", text, hp.error());
        }
    }
    std::println("с запасным значением: {}", parse_hp("???").value_or(10));
}
