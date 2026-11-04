// std::move вместо std::forward крадёт у того, кто дал посмотреть.
#include <print>
#include <string>
#include <utility>

void keep(std::string value) {
    std::print("[{}] ", value);
}

template <typename T>
void relay(T&& arg) {
    keep(std::move(arg));                      // так нельзя: lvalue тоже будет опустошён
}

int main() {
    std::string name = "Ирма";
    relay(name);
    std::println("| а у нас осталось: '{}'", name);
}
