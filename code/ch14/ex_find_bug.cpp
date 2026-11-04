// Цикл по сумке падает.
#include <print>
#include <string>
#include <vector>

std::vector<std::string> make_bag() {
    return {"меч", "щит", "лук"};
}

int main() {
    for (auto it = make_bag().begin(); it != make_bag().end(); ++it) {
        std::println("{}", *it);
    }
}

// build: expect-sanitizer=address:heap-use-after-free
