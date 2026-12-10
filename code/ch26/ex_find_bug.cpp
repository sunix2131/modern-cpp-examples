// Под AddressSanitizer генератор падает.
#include <generator>
#include <print>
#include <string>
#include <string_view>

std::string load_story() {
    return "В глубине подземелья спит старый дракон и сторожит свое золото";
}

std::generator<std::string_view> words(std::string_view text) {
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

// build: expect-sanitizer=address:heap-use-after-free
