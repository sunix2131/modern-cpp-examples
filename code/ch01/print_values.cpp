// То же самое через std::println: шаблон строки и значения.
#include <print>

int main() {
    int coins = 42;
    std::println("Привет, C++!");
    std::println("Монет: {}", coins);
}
