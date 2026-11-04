// Ссылка — второе имя той же переменной.
#include <print>

int main() {
    int hp = 10;
    int& health = hp;          // health — другое имя для hp

    health = 7;                // меняем через новое имя...
    std::println("hp = {}", hp);       // ...изменилось и под старым

    std::println("один и тот же адрес? {}", &hp == &health);
}
