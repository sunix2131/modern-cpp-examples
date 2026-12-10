// std::move вместо std::forward крадет у того, кто дал посмотреть.
#include <print>
#include <string>
#include <utility>

void keep(std::string value) {
    std::print("[{}] ", value);
}

template <typename T>
void relay(T&& arg) {
    keep(std::move(arg));                      // так нельзя: lvalue тоже будет опустошен
}

int main() {
    std::string name = "Ирма";
    relay(name);
    std::println("| а у нас осталось: '{}'", name);
}
