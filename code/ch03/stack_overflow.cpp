// Рекурсия без условия остановки переполняет стек.
#include <print>

int countdown(int n) {
    int padding[64] = {};          // каждому вызову — свой кусок стека
    padding[0] = n;
    return countdown(n - 1) + padding[0];  // так нельзя: нет условия остановки
}

int main() {
    std::println("{}", countdown(10));
}

// build: expect-sanitizer=address:stack-overflow
