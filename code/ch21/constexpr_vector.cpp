// C++20: vector и string внутри constexpr-функции (но не «наружу»).
#include <algorithm>
#include <print>
#include <string>
#include <string_view>
#include <vector>

constexpr int distinct_letters(std::string_view word) {
    std::vector<char> seen;                          // куча — при компиляции!
    for (char c : word) {
        if (std::ranges::find(seen, c) == seen.end()) {
            seen.push_back(c);
        }
    }
    return static_cast<int>(seen.size());           // наружу отдаём только число
}

static_assert(distinct_letters("abracadabra") == 5);

constexpr std::string shout(std::string_view s) {
    std::string result;
    for (char c : s) {
        result.push_back(c >= 'a' && c <= 'z' ? static_cast<char>(c - 'a' + 'A') : c);
    }
    return result;
}

static_assert(shout("hero") == "HERO");               // строка создана и сравнена при компиляции

int main() {
    std::println("{} {}", distinct_letters("dungeon"), shout("goblin"));
}
