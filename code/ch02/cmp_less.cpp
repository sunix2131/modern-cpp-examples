// Честное сравнение чисел разных типов — std::cmp_less (C++20).
#include <print>
#include <utility>

int main() {
    int balance = -1;
    unsigned int limit = 10;
    std::println("std::cmp_less(-1, 10u) = {}", std::cmp_less(balance, limit));
}
