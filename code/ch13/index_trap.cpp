// [] за границей. В libstdc++ 16 без -O срабатывает проверка.
#include <print>
#include <vector>

int main() {
    std::vector<int> loot{10, 20, 30};
    std::println("{}", loot[5]);      // так нельзя: элемента 5 нет
}

// build: expect-abort
