// if constexpr: компилятор оставляет только нужную ветку.
#include <concepts>
#include <print>
#include <string>
#include <type_traits>
#include <vector>

template <typename T>
std::string describe(const T& value) {
    if constexpr (std::integral<T>) {
        return "целое " + std::to_string(value);
    } else if constexpr (std::floating_point<T>) {
        return "дробное " + std::to_string(value);
    } else if constexpr (std::same_as<T, std::string>) {
        return "строка «" + value + "»";            // + для int тут не скомпилировался бы —
    } else {                                         // но эту ветку для int просто выбросят
        return "что-то, размер в байтах: " + std::to_string(sizeof(T));
    }
}

int main() {
    std::println("{}", describe(42));
    std::println("{}", describe(2.5));
    std::println("{}", describe(std::string{"меч"}));
    std::println("{}", describe(std::vector<int>{1, 2}));
}
