// Возврат по значению: копий нет — объект строится сразу на месте.
#include <print>
#include <string>
#include <utility>

struct Loud {
    std::string name;
    explicit Loud(const std::string& n) : name{n} { std::println("  создан {}", name); }
    Loud(const Loud& other) : name{other.name} { std::println("  копия {}", name); }
    Loud(Loud&& other) noexcept : name{std::move(other.name)} { std::println("  перемещение {}", name); }
};

Loud make_temp() {
    return Loud{"временный"};          // C++17: гарантированно без копии и перемещения
}

Loud make_named() {
    Loud result{"именованный"};
    result.name = result.name + "!";
    return result;                     // обычно тоже без копии (NRVO), но это не гарантия
}

int main() {
    std::println("make_temp:");
    Loud a = make_temp();
    std::println("make_named:");
    Loud b = make_named();
    std::println("итог: {}, {}", a.name, b.name);
}
