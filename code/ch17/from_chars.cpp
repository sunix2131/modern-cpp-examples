// from_chars: число из текста — быстро и с честным ответом об ошибке.
#include <charconv>
#include <print>
#include <string_view>
#include <system_error>

void parse(std::string_view text) {
    int value = 0;
    auto [rest, error] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (error == std::errc{}) {
        std::println("[{}] → {} (не прочитано: [{}])", text, value,
                     std::string_view{rest, text.data() + text.size()});
    } else if (error == std::errc::invalid_argument) {
        std::println("[{}] → не число", text);
    } else if (error == std::errc::result_out_of_range) {
        std::println("[{}] → слишком большое", text);
    }
}

int main() {
    parse("42");
    parse("17 золота");
    parse("золото");
    parse("99999999999");
    parse("-5");
}
