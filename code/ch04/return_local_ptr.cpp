// То же самое через указатель — компилятор только предупреждает.
#include <print>

int* make_bonus() {
    int bonus = 5;
    return &bonus;    // так нельзя: адрес переменной, которая сейчас умрёт
}

int main() {
    int* b = make_bonus();
    std::println("{}", *b);
}

// build: expect-diagnostic no-run
