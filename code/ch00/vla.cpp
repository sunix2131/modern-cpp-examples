// Расширение компилятора, которого нет в стандарте C++.
#include <print>

int main() {
    int n = 3;
    int scores[n];  // так нельзя: массив переменной длины — не C++
    std::println("Ячеек: {}", sizeof(scores) / sizeof(scores[0]));
}

// build: expect-warning
