// У каждой переменной есть адрес — номер ее первой ячейки.
#include <print>

int main() {
    int hp = 10;
    int gold = 25;
    double speed = 1.5;
    std::println("hp    = {:>4}, адрес {}", hp, static_cast<const void*>(&hp));
    std::println("gold  = {:>4}, адрес {}", gold, static_cast<const void*>(&gold));
    std::println("speed = {:>4}, адрес {}", speed, static_cast<const void*>(&speed));
}

// build: output-varies
