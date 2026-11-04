// at() проверяет границы и бросает исключение, [] — нет.
#include <print>
#include <stdexcept>
#include <vector>

int main() {
    std::vector<int> loot{10, 20, 30};
    std::println("loot[1] = {}, loot.at(1) = {}", loot[1], loot.at(1));
    try {
        std::println("loot.at(5) = {}", loot.at(5));
    } catch (const std::out_of_range& e) {
        std::println("поймали out_of_range");
    }
}
