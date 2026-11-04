// При росте vector перемещает элементы, только если перемещение noexcept.
#include <print>
#include <string>
#include <utility>
#include <vector>

int copies = 0;
int moves = 0;

struct SafeRune {                    // перемещение обещает не бросать исключений
    std::string text = "руна";
    SafeRune() = default;
    SafeRune(const SafeRune& other) : text{other.text} { copies = copies + 1; }
    SafeRune(SafeRune&& other) noexcept : text{std::move(other.text)} { moves = moves + 1; }
};

struct RiskyRune {                   // то же самое, но без noexcept
    std::string text = "руна";
    RiskyRune() = default;
    RiskyRune(const RiskyRune& other) : text{other.text} { copies = copies + 1; }
    RiskyRune(RiskyRune&& other) : text{std::move(other.text)} { moves = moves + 1; }
};

int main() {
    std::vector<SafeRune> safe;
    for (int i = 0; i < 1000; ++i) {
        safe.emplace_back();         // создать элемент прямо в векторе, без копий
    }
    std::println("с noexcept:  копий {}, перемещений {}", copies, moves);

    copies = 0;
    moves = 0;
    std::vector<RiskyRune> risky;
    for (int i = 0; i < 1000; ++i) {
        risky.emplace_back();
    }
    std::println("без noexcept: копий {}, перемещений {}", copies, moves);
}
