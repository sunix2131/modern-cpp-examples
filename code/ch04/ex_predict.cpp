// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <print>

void add(int a, int& b, int* c) {
    a = a + 1;
    b = b + 1;
    *c = *c + 1;
}

int main() {
    int x = 1;
    int y = 1;
    int z = 1;
    add(x, y, &z);

    int& r = x;
    int* p = &y;
    r = r + 10;
    p = &z;
    *p = *p + 100;

    std::println("{} {} {}", x, y, z);
}
