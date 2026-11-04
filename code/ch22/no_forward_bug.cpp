// Без forward временный объект превращается в lvalue — и копируется.
#include <print>
#include <string>
#include <utility>

struct Loud {
    std::string name;
    explicit Loud(const std::string& n) : name{n} {}
    Loud(const Loud& other) : name{other.name} { std::print("копия "); }
    Loud(Loud&& other) noexcept : name{std::move(other.name)} { std::print("перемещение "); }
};

void keep(Loud value) {
    std::print("[{}] ", value.name);
}

template <typename T>
void relay(T&& arg) {
    keep(arg);                                 // у arg есть имя — значит, это lvalue
}

int main() {
    std::print("rvalue без forward: ");
    relay(Loud{"щит"});                        // хотели переместить, а получили копию
    std::println();
}
