// std::array: размер известен при компиляции, данные — прямо в объекте.
#include <array>
#include <print>

int main() {
    std::array<int, 4> slots{7, 0, 3, 0};     // коробка на 4 места
    slots[1] = 5;
    int sum = 0;
    for (int s : slots) {
        sum = sum + s;
    }
    std::println("мест {}, сумма {}, первый {}, последний {}",
                 slots.size(), sum, slots.front(), slots.back());
    std::println("sizeof = {} (4 × {})", sizeof(slots), sizeof(int));

    std::array<int, 4> copy = slots;          // копируется целиком, как значение
    copy[0] = 100;
    std::println("оригинал {}, копия {}, равны? {}", slots[0], copy[0], slots == copy);
}
