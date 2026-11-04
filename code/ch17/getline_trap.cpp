// >> оставляет перевод строки, и getline читает пустоту.
#include <iostream>
#include <print>
#include <string>

int main() {
    int level = 0;
    std::string name;
    std::cin >> level;                  // прочитал «3», а '\n' остался в потоке
    std::getline(std::cin, name);       // сразу наткнулся на '\n' — пустая строка
    std::println("уровень {}, имя [{}]", level, name);
    std::getline(std::cin, name);       // а вот и настоящее имя
    std::println("со второй попытки: [{}]", name);
}

// build: stdin=getline_trap.input
