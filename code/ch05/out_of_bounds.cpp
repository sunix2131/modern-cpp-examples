// Выход за границы массива.
#include <array>
#include <print>

int main() {
    std::array<int, 3> loot = {10, 20, 30};
    int index = 3;                          // индексы — только 0, 1, 2
    std::println("{}", loot[index]);        // так нельзя: элемента [3] нет
}

// build: expect-abort
