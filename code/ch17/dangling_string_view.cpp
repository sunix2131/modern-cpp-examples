// string_view на временную строку.
#include <print>
#include <string>
#include <string_view>

std::string make_title() {
    return "Подземелье: уровень первый, сырой и тёмный";
}

int main() {
    std::string_view title = make_title();   // так нельзя: строка умрёт в конце строки
    std::println("{}", title);
}

// build: expect-sanitizer=address:heap-use-after-free
