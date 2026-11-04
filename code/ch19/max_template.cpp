// Шаблон функции: одна «формочка» — функции для любых типов.
#include <print>
#include <string>

template <typename T>
T larger(T a, T b) {
    return a < b ? b : a;
}

int main() {
    std::println("{}", larger(3, 7));                                   // T = int
    std::println("{}", larger(2.5, 1.5));                               // T = double
    std::println("{}", larger(std::string{"меч"}, std::string{"лук"})); // T = std::string
    std::println("{}", larger<double>(3, 7.5));                         // T указан явно
}
