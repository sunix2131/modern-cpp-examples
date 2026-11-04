// Смотрим на биты: {:08b} печатает число в двоичном виде, 8 знаков.
#include <cstdint>
#include <print>

int main() {
    std::uint8_t five = 5;
    std::println("5   -> {:08b}", five);

    // Отрицательные числа — в дополнительном коде (two's complement).
    // static_cast<std::uint8_t> показывает те же 8 бит, но как беззнаковое число.
    std::int8_t minus_five = -5;
    std::int8_t minus_one = -1;
    std::println("-5  -> {:08b}", static_cast<std::uint8_t>(minus_five));
    std::println("-1  -> {:08b}", static_cast<std::uint8_t>(minus_one));
    std::println("-1 как беззнаковое: {}", static_cast<std::uint8_t>(minus_one));
}
