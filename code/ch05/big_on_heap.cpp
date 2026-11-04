// Большие данные — на кучу: std::vector сам берёт память на складе.
#include <print>
#include <vector>

int main() {
    std::vector<int> map(10'000'000);    // 40 МБ — на куче, это нормально
    map[0] = 1;
    std::println("клеток: {}, первая: {}", map.size(), map[0]);
}   // vector сам вернёт память на склад
