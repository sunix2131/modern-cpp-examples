// Тот же заголовок в двух файлах — и никаких multiple definition.
#include "damage.h"

#include <print>

int hit(int attack);

int main() {
    int a = hit(5);
    int b = hit(9);
    std::println("урон: {} и {}, ударов всего: {}", a, b, total_hits);
}
