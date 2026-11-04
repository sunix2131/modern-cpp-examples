// Дробные числа приблизительны.
#include <print>

int main() {
    double a = 0.1 + 0.2;
    std::println("0.1 + 0.2 = {}", a);
    std::println("с 20 знаками: {:.20f}", a);
    std::println("0.1 + 0.2 == 0.3 ? {}", a == 0.3);

    float big = 16'777'216.0f;   // 2 в степени 24
    float bigger = big + 1.0f;
    std::println("{} + 1 = {}", big, bigger);
}
