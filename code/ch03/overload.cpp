// Перегрузка: одно имя — несколько функций с разными параметрами.
#include <print>

void describe(int value)    { std::println("целое: {}", value); }
void describe(double value) { std::println("дробное: {}", value); }
void describe(bool value)   { std::println("да/нет: {}", value); }
void describe(int x, int y) { std::println("клетка ({}, {})", x, y); }

int main() {
    describe(42);
    describe(3.5);
    describe(true);
    describe(2, 7);
    describe(2.5f);   // float: точного совпадения нет, ближайшее — double
}
