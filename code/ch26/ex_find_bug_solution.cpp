// Корутина хранит строку у себя — параметр по значению.
#include <generator>
#include <print>
#include <string>
#include <string_view>

std::string load_story() {
    return "В глубине подземелья спит старый дракон и сторожит своё золото";
}

std::generator<std::string_view> words(std::string story) {   // копия живёт в кадре корутины
    std::string_view text = story;
    while (!text.empty()) {
        auto space = text.find(' ');
        co_yield text.substr(0, space);
        text.remove_prefix(space == std::string_view::npos ? text.size() : space + 1);
    }
}

int main() {
    auto story = words(load_story());       // генератор отложим — прочитаем чуть позже
    int count = 0;
    for (std::string_view w : story) {
        std::println("{}: {}", ++count, w);
    }
}

// build: sanitize=address
