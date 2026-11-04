// Беззнаковые числа ходят по кругу, как счётчик пробега.
#include <cstdint>
#include <limits>
#include <print>

int main() {
    std::uint8_t steps = 254;
    ++steps;                              // 255
    std::println("шагов: {}", steps);
    ++steps;                              // 256 не помещается в 8 бит...
    std::println("шагов: {}", steps);     // ...и счётчик обнуляется

    unsigned int big = std::numeric_limits<unsigned int>::max();
    std::println("max unsigned int = {}", big);
    big = big + 1;
    std::println("max + 1          = {}", big);
}
