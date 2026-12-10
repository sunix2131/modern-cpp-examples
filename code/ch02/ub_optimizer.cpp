// Оптимизатор верит, что переполнения int не бывает.
#include <limits>
#include <print>

bool will_grow(int x) {
    return x + 1 > x;  // для x == max это переполнение, то есть UB
}

int main(int argc, char*[]) {
    // argc при обычном запуске равен 1, поэтому x == максимум int.
    // Берем его из argc, чтобы компилятор не знал значение заранее.
    int x = std::numeric_limits<int>::max() - 1 + argc;
    std::println("x = {}, x + 1 > x ? {}", x, will_grow(x));
}

// build: no-run
