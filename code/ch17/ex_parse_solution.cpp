// Разбор «ключ=значение;…» без копий.
#include <charconv>
#include <print>
#include <ranges>
#include <string_view>

struct Status {
    int hp = 0;
    int gold = 0;
    int level = 1;
};

bool to_int(std::string_view text, int& out) {
    auto [rest, error] = std::from_chars(text.data(), text.data() + text.size(), out);
    return error == std::errc{} && rest == text.data() + text.size();   // все прочитано
}

bool parse_status(std::string_view line, Status& status) {
    for (auto part : line | std::views::split(';')) {
        std::string_view pair{part};
        auto eq = pair.find('=');
        if (eq == std::string_view::npos) {
            return false;
        }
        std::string_view key = pair.substr(0, eq);
        std::string_view value = pair.substr(eq + 1);
        int number = 0;
        if (!to_int(value, number)) {
            return false;
        }
        if (key == "hp") {
            status.hp = number;
        } else if (key == "gold") {
            status.gold = number;
        } else if (key == "level") {
            status.level = number;
        } else {
            return false;                                  // незнакомый ключ
        }
    }
    return true;
}

int main() {
    Status s;
    std::println("{}: hp {}, gold {}, level {}", parse_status("hp=7;gold=25;level=2", s), s.hp, s.gold, s.level);
    Status bad;
    std::println("{}", parse_status("hp=7;gold=много", bad));
    std::println("{}", parse_status("hp=7;mana=3", bad));
}
