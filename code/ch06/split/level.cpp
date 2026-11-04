// Файл реализации — «глава»: определения.
#include "level.h"

#include <print>

int count_walls(int width, int height) {
    return 2 * width + 2 * (height - 2);   // рамка из стен по краю
}

void print_size(int width, int height) {
    std::println("Уровень {}×{}, стен по краю: {}", width, height, count_walls(width, height));
}
