// Ручная работа со складом через new и delete.
#include <print>

int main() {
    int* gold = new int{25};        // попросить место на куче
    *gold = *gold + 10;
    std::println("золото: {}", *gold);
    delete gold;                    // вернуть место — ВРУЧНУЮ, не забыть!
    gold = nullptr;                 // чтобы случайно не воспользоваться снова
}
