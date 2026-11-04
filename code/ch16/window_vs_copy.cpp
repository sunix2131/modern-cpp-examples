// View — окно, а не копия: изменения в контейнере видны через него.
#include <print>
#include <ranges>
#include <vector>

int main() {
    std::vector<int> gold{10, 20, 30};
    auto doubled = gold | std::views::transform([](int g) { return g * 2; });

    std::print("через окно:");
    for (int g : doubled) {
        std::print(" {}", g);
    }
    std::println();

    gold[0] = 100;                                   // меняем сам контейнер
    std::print("снова через окно:");
    for (int g : doubled) {
        std::print(" {}", g);                        // окно показывает новое
    }
    std::println();
    std::println("размер окна: {}, sizeof окна: {} байт", doubled.size(), sizeof(doubled));
}
