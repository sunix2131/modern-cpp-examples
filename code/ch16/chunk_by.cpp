// C++23: chunk — по кускам заданного размера, chunk_by — по признаку, slide — окно.
#include <print>
#include <ranges>
#include <vector>

int main() {
    std::vector<int> log{1, 1, 2, 2, 2, 3, 1, 1};   // номера комнат, по которым шёл герой

    for (auto group : log | std::views::chunk_by([](int a, int b) { return a == b; })) {
        std::print("комната {} × {}; ", group.front(), group.size());
    }
    std::println();

    for (auto page : log | std::views::chunk(3)) {
        std::print("[");
        for (int room : page) {
            std::print(" {}", room);
        }
        std::print(" ] ");
    }
    std::println();

    for (auto pair : log | std::views::slide(2)) {   // соседние пары: переходы
        if (pair[0] != pair[1]) {
            std::print("{}→{} ", pair[0], pair[1]);
        }
    }
    std::println();
}
