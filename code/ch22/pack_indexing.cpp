// C++26: индексирование пакета — Ts...[0] и args...[0].
#include <print>
#include <string>

template <typename... Ts>
void first_and_last(const Ts&... args) {
    constexpr std::size_t n = sizeof...(args);
    std::println("первый: {}, последний: {}", args...[0], args...[n - 1]);
}

int main() {
    first_and_last(1, "два", 3.0, std::string{"четыре"});
}

// build: std=c++26
