// Генератор — торговый автомат: выдал шоколадку и замер до следующей просьбы.
#include <generator>
#include <print>
#include <string>

std::generator<std::string> vending_machine() {
    std::println("  автомат: включаюсь");
    co_yield "шоколадку";                   // отдать значение и уснуть
    std::println("  автомат: щёлк");
    co_yield "вафлю";
    std::println("  автомат: щёлк");
    co_yield "леденец";
    std::println("  автомат: пусто, выключаюсь");
}

int main() {
    std::println("main: создаю автомат");
    auto machine = vending_machine();       // тело ещё НЕ выполняется
    std::println("main: начинаю брать");
    for (const std::string& snack : machine) {
        std::println("main: взял {}", snack);
    }
    std::println("main: всё");
}
