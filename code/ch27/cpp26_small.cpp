// C++26: насыщающая арифметика и плейсхолдер _.
#include <cstdint>
#include <map>
#include <numeric>
#include <print>

int main() {
    std::uint8_t hp = 250;
    std::println("обычное +10: {}", static_cast<std::uint8_t>(hp + 10));    // переполнилось по кругу
    std::println("saturating_add: {}", std::saturating_add<std::uint8_t>(hp, 10));   // упёрлось в 255
    std::println("saturating_sub: {}", std::saturating_sub<std::uint8_t>(3, 10));    // упёрлось в 0

    std::map<std::string, int> prices{{"меч", 40}, {"зелье", 15}};
    for (const auto& [_, price] : prices) {             // имя ключа не нужно — «_»
        std::print("{} ", price);
    }
    std::println();
}

// build: std=c++26
