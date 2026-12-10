// remove не удаляет: он сдвигает «хорошие» вперед. Удаляет erase.
#include <algorithm>
#include <print>
#include <vector>

void show(const char* title, const std::vector<int>& v) {
    std::print("{:<14}", title);
    for (int x : v) {
        std::print(" {}", x);
    }
    std::println("  (size {})", v.size());
}

int main() {
    std::vector<int> v{1, 0, 2, 0, 3};
    show("было:", v);
    auto new_end = std::remove(v.begin(), v.end(), 0);   // нули «удалены»?
    show("после remove:", v);                             // хвост — мусор, размер прежний
    v.erase(new_end, v.end());                            // а теперь — по-настоящему
    show("после erase:", v);
}
