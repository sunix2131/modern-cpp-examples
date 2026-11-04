// Программа из двух файлов: main.cpp только ОБЪЯВЛЯЕТ greet().
#include <print>

void greet();  // «где-то есть функция greet» — обещание, которое проверит компоновщик

int main() {
    std::println("Начинаем.");
    greet();
}
