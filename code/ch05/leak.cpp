// Взяли место на складе и забыли вернуть.
#include <print>

int make_chest() {
    int* chest = new int{25};   // взяли место
    int gold = *chest;
    return gold;                // так нельзя: delete забыт — место потеряно навсегда
}

int main() {
    int total = 0;
    for (int i = 0; i < 3; ++i) {
        total = total + make_chest();
    }
    std::println("золота: {}", total);
}

// build: expect-sanitizer=address:detected_memory_leaks
