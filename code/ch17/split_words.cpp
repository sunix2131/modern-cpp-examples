// Разбор команды на слова без копий: split + string_view.
#include <print>
#include <ranges>
#include <string_view>
#include <vector>

std::vector<std::string_view> words(std::string_view line) {
    std::vector<std::string_view> result;
    for (auto part : line | std::views::split(' ')) {
        std::string_view word{part};
        if (!word.empty()) {                          // два пробела подряд дают пустые куски
            result.push_back(word);
        }
    }
    return result;
}

int main() {
    std::string_view command = "взять  меч и  щит";
    auto list = words(command);
    std::println("слов: {}", list.size());
    for (std::string_view w : list) {
        std::print("[{}]", w);
    }
    std::println();
    std::println("глагол: {}, предмет: {}", list[0], list[1]);
}
