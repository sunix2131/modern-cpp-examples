// Ручная уборка забывается на раннем return.
#include <print>

bool open_chest(int key) {
    int* loot = new int{25};          // взяли ресурс
    if (key != 7) {
        std::println("Не тот ключ!");
        return false;                 // ранний выход: delete не выполнится
    }
    std::println("Добыча: {}", *loot);
    delete loot;                      // уборка — только на «счастливом» пути
    return true;
}

int main() {
    open_chest(3);
    open_chest(7);
}

// build: expect-sanitizer=address:detected_memory_leaks
