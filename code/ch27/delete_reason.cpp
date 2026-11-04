// C++26: = delete("причина") — компилятор объяснит, почему нельзя.
#include <print>

void pay(int coins) {
    std::println("заплачено {} монет", coins);
}
void pay(double) = delete("дробных монет не бывает — округли явно");

int main() {
    pay(10);
    pay(2.5);                               // ошибка с нашим текстом
}

// build: std=c++26 expect-error
