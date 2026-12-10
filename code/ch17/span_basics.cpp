// std::span — окно на чужой массив: vector, array, C-массив — все равно.
#include <array>
#include <print>
#include <span>
#include <vector>

int total(std::span<const int> values) {          // одна функция для всех «рядов чисел»
    int sum = 0;
    for (int v : values) {
        sum = sum + v;
    }
    return sum;
}

void double_all(std::span<int> values) {          // без const — можно менять
    for (int& v : values) {
        v = v * 2;
    }
}

int main() {
    std::vector<int> loot{5, 10, 20, 40};
    std::array<int, 3> potions{1, 2, 3};
    int raw[] = {7, 7};

    std::println("{} {} {}", total(loot), total(potions), total(raw));
    std::println("первые два: {}", total(std::span{loot}.first(2)));
    double_all(std::span{loot}.subspan(1, 2));     // удвоить только середину
    std::println("{} {} {} {}", loot[0], loot[1], loot[2], loot[3]);
}
