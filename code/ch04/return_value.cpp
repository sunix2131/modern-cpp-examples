// Возвращать результат лучше, чем писать в параметр-«выход».
#include <print>

// Так можно, но читается хуже: непонятно, что result — это выход.
void doubled_out(int value, int& result) {
    result = value * 2;
}

// Так лучше: результат виден в сигнатуре.
int doubled(int value) {
    return value * 2;
}

int main() {
    int a = 0;
    doubled_out(21, a);
    int b = doubled(21);
    std::println("{} {}", a, b);
}
