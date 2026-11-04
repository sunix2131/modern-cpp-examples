// Указатель пережил переменную, на которую смотрел.
#include <print>

int main() {
    int* treasure = nullptr;
    {
        int gold = 100;
        treasure = &gold;
    }                                   // gold умер здесь
    std::println("{}", *treasure);      // так нельзя: смотрим на умершего
}

// build: expect-sanitizer=address:stack-use-after-scope
