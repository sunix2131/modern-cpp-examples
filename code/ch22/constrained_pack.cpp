// Ограничения для пакета: концепт для каждого элемента.
#include <concepts>
#include <print>
#include <string>

int sum_damage(std::integral auto... hits) {          // каждый аргумент — целый
    return (0 + ... + hits);
}

template <typename... Ts>
    requires (std::convertible_to<Ts, std::string> && ...)   // все — что-то строковое
std::string join(const Ts&... words) {
    std::string result;
    ((result += std::string{words} + " "), ...);
    return result;
}

int main() {
    std::println("{}", sum_damage(3, 5, 2));
    std::println("{}", sum_damage());
    std::println("[{}]", join("огненный", std::string{"шар"}, "Ирмы"));
}
