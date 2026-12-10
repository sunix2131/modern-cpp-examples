// Перегрузка по концептам: выбирается самая точная подходящая версия.
#include <concepts>
#include <print>
#include <string>

void describe(const auto&) { std::println("что-то"); }                                   // для всех
void describe(const std::integral auto& x) { std::println("целое {}", x); }              // уже
void describe(const std::signed_integral auto& x) { std::println("целое со знаком {}", x); }   // еще уже
void describe(const std::floating_point auto& x) { std::println("дробное {}", x); }

int main() {
    describe(42);                     // signed_integral точнее integral
    describe(42u);                    // unsigned: подходит только integral
    describe(2.5);
    describe(std::string{"меч"});
}
