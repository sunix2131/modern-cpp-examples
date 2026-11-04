// std::string — вектор символов с удобствами.
#include <print>
#include <string>

int main() {
    std::string name = "Ирма";
    std::string title = name + " Отважная";       // склейка
    title += "!";
    std::println("{} (байт: {})", title, title.size());

    std::string spell = "fireball";
    spell[0] = 'F';
    std::println("{}", spell);
    std::println("подстрока: {}", spell.substr(4, 4));
    std::println("'ball' на позиции {}", spell.find("ball"));
    std::println("начинается с 'Fire'? {}", spell.starts_with("Fire"));
    std::println("есть 'xyz'? {}", spell.find("xyz") != std::string::npos);
}
