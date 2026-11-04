// do { } while (false) делает из макроса одну инструкцию.
#include <print>

int failures = 0;

#define CHECK(cond)                                         \
    do {                                                    \
        if (!(cond)) {                                      \
            ++failures;                                     \
            std::println("ПРОВАЛ: {}", #cond);              \
        }                                                   \
    } while (false)

void check_hp(int hp, bool hard_mode) {
    if (hard_mode)
        CHECK(hp > 0);
    else
        CHECK(hp > 5);
}

int main() {
    check_hp(3, true);
    check_hp(3, false);                     // а в обычном режиме 3 HP — мало
    std::println("провалов: {}", failures);
}
