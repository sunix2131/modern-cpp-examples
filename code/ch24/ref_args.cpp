// Аргументы потока копируются; ссылку нужно попросить явно — std::ref.
#include <functional>
#include <print>
#include <thread>

void add_gold(int& purse, int amount) {
    purse += amount;
}

void show(const int& purse) {
    std::println("в потоке: {}", purse);
}

int main() {
    int purse = 10;
    // std::jthread t{add_gold, purse, 5};      // не соберется: копию нельзя привязать к int&
    {
        std::jthread t{add_gold, std::ref(purse), 5};
    }
    std::println("после std::ref: {}", purse);

    {
        std::jthread t{show, purse};            // const int& — соберется, но поток видит копию
        purse = 100;                            // копия уже сделана: поток этого не увидит
    }
    std::println("в main: {}", purse);
}
