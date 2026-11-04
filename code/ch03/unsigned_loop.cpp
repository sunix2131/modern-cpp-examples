// Обратный отсчёт с unsigned никогда не кончается.
#include <print>

int main() {
    for (unsigned int i = 3; i >= 0; --i) {  // так нельзя: unsigned всегда >= 0
        std::println("{}", i);
    }
}

// build: expect-diagnostic no-run flags=-Wtype-limits
