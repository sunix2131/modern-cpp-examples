// C++26: контракты — pre, post и contract_assert прямо в объявлении функции.
#include <print>

int heal(const int hp, const int amount)
    pre(amount > 0)                         // предусловие: лечим на положительное число
    post(result : result >= hp)             // постусловие: здоровья не стало меньше
{
    contract_assert(hp >= 0);               // проверка посреди тела
    return hp + amount;
}

int main() {
    std::println("{}", heal(5, 3));
    std::println("{}", heal(5, -1));        // нарушение pre — программа остановится
}

// build: gcc-only std=c++26 link=-lstdc++exp expect-abort
