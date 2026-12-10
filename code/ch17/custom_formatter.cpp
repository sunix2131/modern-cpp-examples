// Свой formatter: научим std::format печатать Position.
#include <format>
#include <print>

struct Position {
    int x = 0;
    int y = 0;
};

template <>
struct std::formatter<Position> : std::formatter<std::string> {   // берем разбор формата у строки
    auto format(Position p, std::format_context& ctx) const {
        return std::formatter<std::string>::format(std::format("({}, {})", p.x, p.y), ctx);
    }
};

int main() {
    Position hero{3, 1};
    std::println("герой в {}", hero);
    std::println("[{:>10}] [{:<10}]", hero, Position{12, 4});   // ширина работает
}
