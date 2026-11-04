// Должно напечатать ровно 5 шагов — с 1 по 5.
#include <print>

int main() {
    for (int step = 0; step <= 5; ++step) {
        std::println("Шаг {}", step);
    }
}
