// Самодельный CHECK врёт в режиме «hard».
#include <print>

int failures = 0;

#define CHECK(cond) if (!(cond)) ++failures, std::println("ПРОВАЛ: {}", #cond)

void check_hp(int hp, bool hard_mode) {
    if (hard_mode)
        CHECK(hp > 0);
    else
        CHECK(hp > 5);
}

int main() {
    check_hp(3, true);                      // в тяжёлом режиме 3 HP — нормально
    std::println("провалов: {}", failures);
}

// build: expect-warning
