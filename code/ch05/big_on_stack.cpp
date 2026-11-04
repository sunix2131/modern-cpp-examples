// Слишком большой объект на стеке.
#include <array>
#include <print>

int main() {
    std::array<int, 10'000'000> map{};   // так нельзя: 40 МБ не влезут в стек 8 МБ
    map[0] = 1;
    std::println("{}", map[0]);
}

// build: expect-sanitizer=address:stack-overflow
