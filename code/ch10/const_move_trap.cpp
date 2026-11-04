// std::move от const-объекта тихо превращается в копию.
#include <print>
#include <string>
#include <utility>

struct Loud {
    std::string name = "свиток";
    Loud() = default;
    Loud(const Loud& other) : name{other.name} { std::println("  копия"); }
    Loud(Loud&& other) noexcept : name{std::move(other.name)} { std::println("  перемещение"); }
};

int main() {
    const Loud sealed;
    Loud a = std::move(sealed);    // сюрприз: копия, ведь const нельзя «опустошить»
    Loud open;
    Loud b = std::move(open);      // перемещение
    std::println("{} {}", a.name, b.name);
}
