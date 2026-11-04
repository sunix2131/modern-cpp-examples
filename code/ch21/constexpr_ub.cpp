// Неопределённое поведение при вычислении на этапе компиляции — ошибка сборки.
#include <climits>

constexpr int double_it(int x) {
    return x * 2;                            // при x = INT_MAX — переполнение
}

constexpr int big = double_it(INT_MAX);      // компилятор не позволит

int main() {
    return big;
}

// build: expect-error
