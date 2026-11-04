// Наибольший из любого числа аргументов.
#include <print>
#include <string>

template <typename T, typename... Rest>
T largest(T first, Rest... rest) {
    T result = first;
    ((result = result < rest ? T(rest) : result), ...);     // пройти по всем, запоминая лучший
    return result;
}

int main() {
    std::println("{}", largest(3, 9, 4, 1));
    std::println("{}", largest(2.5));
    std::println("{}", largest(std::string{"лук"}, std::string{"щит"}, std::string{"меч"}));
}
