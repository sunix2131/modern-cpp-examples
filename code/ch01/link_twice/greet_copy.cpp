// Кто-то скопировал greet() в еще один файл.
#include <print>

void greet() {  // так нельзя: второе определение той же функции
    std::println("Я тоже greet!");
}
