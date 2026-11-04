// Храним значение, а не адрес.
#include <print>

int main() {
    int last = 0;
    for (int i = 0; i < 3; ++i) {
        int loot = i * 10;
        last = loot;
    }
    std::println("последняя добыча: {}", last);
}
