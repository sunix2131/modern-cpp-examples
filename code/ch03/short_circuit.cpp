// Короткое замыкание: правая часть && вычисляется, только если левая true.
#include <print>

bool open_door() {
    std::println("  (пытаемся открыть дверь)");
    return true;
}

int main() {
    bool has_key = false;
    std::println("Ключа нет:");
    if (has_key && open_door()) {
        std::println("  Дверь открыта");
    }

    has_key = true;
    std::println("Ключ есть:");
    if (has_key && open_door()) {
        std::println("  Дверь открыта");
    }
}
