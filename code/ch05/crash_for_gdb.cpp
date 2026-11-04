// Программа, которая падает, — разбираем её отладчиком gdb.
#include <print>

int read_gold(const int* chest) {
    return *chest;                         // chest окажется nullptr
}

int open_chest(int number) {
    const int* chest = nullptr;
    if (number == 1) {
        static int first = 25;
        chest = &first;
    }
    return read_gold(chest);
}

int main() {
    std::println("сундук 1: {}", open_chest(1));
    std::println("сундук 2: {}", open_chest(2));
}

// build: expect-abort
