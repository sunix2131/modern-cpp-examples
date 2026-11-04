// Координаты должны поменяться местами.
#include <print>

void swap_coords(int a, int b) {
    int tmp = a;
    a = b;
    b = tmp;
}

int main() {
    int x = 3;
    int y = 8;
    swap_coords(x, y);
    std::println("x = {}, y = {}", x, y);   // ожидали x = 8, y = 3
}
