// Рекурсия: функция вызывает саму себя. Отступ показывает глубину стека.
#include <print>
#include <string>

int factorial(int n, int depth) {
    std::string indent(depth * 2, ' ');            // depth*2 пробелов
    std::println("{}factorial({}) вызвана", indent, n);
    if (n <= 1) {
        std::println("{}factorial({}) = 1 — дно", indent, n);
        return 1;
    }
    int result = n * factorial(n - 1, depth + 1);
    std::println("{}factorial({}) = {}", indent, n, result);
    return result;
}

int main() {
    factorial(4, 0);
}
