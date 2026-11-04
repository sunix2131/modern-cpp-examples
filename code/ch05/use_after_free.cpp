// Обращение к памяти после delete.
#include <print>

int main() {
    int* gold = new int{100};    // взяли место на складе (так делали раньше)
    delete gold;                 // вернули
    std::println("{}", *gold);   // так нельзя: место уже не наше
}

// build: expect-sanitizer=address:heap-use-after-free
