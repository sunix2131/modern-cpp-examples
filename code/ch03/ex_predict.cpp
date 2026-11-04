// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <print>

int twice(int x) { return x * 2; }

int main() {
    for (int i = 1; i <= 6; ++i) {
        if (i % 2 == 0) {
            continue;
        }
        if (i == 5) {
            break;
        }
        std::print("{} ", twice(i));
    }
    std::println();

    int n = 3;
    while (n --> 0) {
        std::print("{} ", n);
    }
    std::println();
}
