// Функции: имя, параметры, возвращаемое значение.
#include <print>

int damage(int attack, int armor) {     // два параметра, возвращает int
    int result = attack - armor;
    if (result < 1) {
        return 1;                        // хотя бы 1 урона всегда
    }
    return result;
}

void print_hp(int hp, int max_hp) {     // void — ничего не возвращает
    std::println("HP {}/{}", hp, max_hp);
}

int main() {
    int hp = 10;
    hp = hp - damage(7, 3);
    print_hp(hp, 10);
    hp = hp - damage(2, 5);
    print_hp(hp, 10);
}
