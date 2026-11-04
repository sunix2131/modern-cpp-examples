// Инстанцирование: для каждого типа компилятор пишет свою функцию.
#include <print>

template <typename T>
T twice(T value) {
    return value + value;
}

int main() {
    std::println("{} {} {}", twice(21), twice(1.25), twice(5));   // int, double, снова int
}
