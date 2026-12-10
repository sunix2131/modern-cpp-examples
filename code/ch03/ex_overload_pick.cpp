// Одна из строк не соберется.
#include <print>

void describe(int value)    { std::println("целое: {}", value); }
void describe(double value) { std::println("дробное: {}", value); }
void describe(bool value)   { std::println("да/нет: {}", value); }

int main() {
    describe('A');
    describe(7L);
}

// build: expect-error
