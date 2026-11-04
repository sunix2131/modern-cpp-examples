// Fold по запятой: сделать что-то с каждым аргументом по порядку.
#include <print>
#include <string>

template <typename... Ts>
void log_line(const Ts&... parts) {
    std::print("[журнал]");
    ((std::print(" {}", parts)), ...);       // для каждого — print, слева направо
    std::println();
}

int main() {
    std::string hero = "Ирма";
    int hp = 7;
    log_line(hero, "получает", 3, "урона, осталось", hp, "HP");
    log_line("тишина");
}
