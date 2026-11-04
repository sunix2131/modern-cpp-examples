// Сравнение знакового и беззнакового.
#include <print>

int main() {
    int balance = -1;
    unsigned int limit = 10;
    if (balance < limit) {  // так нельзя: -1 превращается в 4294967295
        std::println("баланс меньше лимита");
    } else {
        std::println("баланс НЕ меньше лимита?!");
    }
}

// build: expect-warning
