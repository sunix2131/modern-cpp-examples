// Пакет параметров: функция для любого числа аргументов любых типов.
#include <print>
#include <string>

template <typename... Ts>
void count_args(const Ts&... args) {
    std::println("аргументов: {} (sizeof...(args) = {})", sizeof...(Ts), sizeof...(args));
}

int main() {
    count_args();
    count_args(42);
    count_args("гоблин", 3, 2.5, std::string{"меч"});
}
