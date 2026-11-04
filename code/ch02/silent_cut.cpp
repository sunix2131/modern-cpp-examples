// А знак = молча отрезает дробную часть.
#include <print>

int main() {
    double price = 3.99;
    int coins = price;           // никакой ошибки: 3.99 превратилось в 3
    std::println("монет: {}", coins);

    int honest = static_cast<int>(price);  // то же самое, но видно, что мы этого хотим
    std::println("монет: {}", honest);
}
