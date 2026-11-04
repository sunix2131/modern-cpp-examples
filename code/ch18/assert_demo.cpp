// assert — проверка «этого не может быть» для отладочной сборки.
#include <cassert>
#include <print>

static_assert(sizeof(int) >= 4, "нужен хотя бы 32-битный int");   // проверка при компиляции

int damage(int strength, int armor) {
    assert(strength >= 0 && "сила не бывает отрицательной");         // ошибка программиста
    int d = strength - armor;
    return d > 0 ? d : 0;
}

int main() {
    std::println("урон: {}", damage(7, 3));
    std::println("урон: {}", damage(-5, 3));                         // баг в вызывающем коде
}

// build: expect-abort
