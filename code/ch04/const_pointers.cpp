// const и указатели: что именно заперто.
#include <print>

int main() {
    int hp = 10;
    int gold = 25;

    const int* look = &hp;      // заперто ЗНАЧЕНИЕ: через look менять нельзя
    look = &gold;               // ...а саму записку переписать можно
    std::println("*look = {}", *look);

    int* const fixed = &hp;     // заперта ЗАПИСКА: всегда указывает на hp
    *fixed = 3;                 // ...а значение менять можно
    std::println("hp = {}", hp);

    const int* const both = &gold;  // заперто всё
    std::println("*both = {}", *both);
}
