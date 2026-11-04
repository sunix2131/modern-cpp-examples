// Функция обещала вернуть int, но не на всех путях.
#include <print>

int sign(int x) {
    if (x > 0) {
        return 1;
    } else if (x < 0) {
        return -1;
    }
}   // так нельзя: при x == 0 до return дело не доходит

int main() {
    std::println("{}", sign(0));
}

// build: expect-diagnostic no-run
