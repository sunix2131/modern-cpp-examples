// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <print>
#include <string_view>

int main() {
    std::println("[{:>5}|{:<4}|{:^7}]", 42, "ab", "mid");
    std::println("[{:05.1f}] [{:#06x}] [{:+d}]", 3.14159, 255, -7);
    std::println("{2}{1}{0}{1}{2}", 'a', 'b', 'c');

    std::string_view text = "сундук открыт";
    std::string_view word = text.substr(0, 12);     // байты!
    text.remove_suffix(13);                          // « открыт» — 1 + 12 байт
    std::println("[{}] [{}] {}", word, text, word == text);
}
