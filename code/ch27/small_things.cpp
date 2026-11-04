// Мелкие удобства C++23.
#include <bit>
#include <cstdint>
#include <print>
#include <utility>
#include <vector>

enum class Cell : unsigned char { Wall, Floor, Chest, Exit };

char symbol(Cell c) {
    switch (c) {
        case Cell::Wall:  return '#';
        case Cell::Floor: return '.';
        case Cell::Chest: return '$';
        case Cell::Exit:  return '>';
    }
    std::unreachable();                     // «сюда попасть нельзя»: обещание компилятору
}

int halve(int gold) {
    [[assume(gold >= 0)]];                  // подсказка оптимизатору; проверки нет!
    return gold / 2;
}

int main() {
    std::println("to_underlying: {}", std::to_underlying(Cell::Chest));   // вместо static_cast
    std::println("symbol: {}", symbol(Cell::Exit));
    std::println("halve: {}", halve(25));
    std::println("byteswap: {:08x}", std::byteswap(std::uint32_t{0x11223344}));

    std::vector<int> loot{1, 2, 3};
    auto copy = auto(loot);                 // явная копия-prvalue (C++23 auto(x))
    copy.push_back(4);
    std::println("loot {}, copy {}", loot, copy);
}
