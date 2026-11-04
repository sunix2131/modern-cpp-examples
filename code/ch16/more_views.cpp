// drop, reverse, keys, values, split, join_with.
#include <map>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

int main() {
    std::vector<int> turns{1, 2, 3, 4, 5, 6};
    for (int t : turns | std::views::drop(2) | std::views::reverse) {   // без первых двух, с конца
        std::print("{} ", t);
    }
    std::println();

    std::map<std::string, int> prices{{"меч", 40}, {"зелье", 15}, {"карта", 60}};
    for (const std::string& name : prices | std::views::keys) {
        std::print("{} ", name);
    }
    int total = 0;
    for (int p : prices | std::views::values) {
        total = total + p;
    }
    std::println("| всего {}", total);

    std::string_view command = "взять меч и щит";
    for (auto word : command | std::views::split(' ')) {
        std::print("[{}]", std::string_view{word});
    }
    std::println();

    std::vector<std::string> party{"Ирма", "Тан", "Ворон"};
    auto joined = party | std::views::join_with(std::string_view{", "});   // C++23
    std::println("отряд: {}", std::string(joined.begin(), joined.end()));
}
