// Что не так с last?
#include <print>

int main() {
    int* last = nullptr;
    for (int i = 0; i < 3; ++i) {
        int loot = i * 10;
        last = &loot;
    }
    std::println("последняя добыча: {}", *last);
}

// build: expect-sanitizer=address:stack-use-after-scope
