// Указатель — переменная, в которой лежит адрес.
#include <print>

int main() {
    int hp = 10;
    int gold = 25;

    int* p = &hp;                   // p хранит адрес hp
    std::println("*p = {}", *p);    // * — «пойди по адресу и возьми значение»
    *p = 7;                         // пишем по адресу
    std::println("hp = {}", hp);

    p = &gold;                      // указатель можно перенацелить
    *p = *p + 5;
    std::println("gold = {}", gold);

    p = nullptr;                    // «никуда не указывает»
    if (p != nullptr) {
        std::println("это не напечатается");
    } else {
        std::println("p пуст");
    }
}
