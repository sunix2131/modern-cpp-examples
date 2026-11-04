// Передача по ссылке: функция работает с самой переменной.
#include <print>

void move_right(int& x) {                        // & — ссылка
    x = x + 1;                                   // меняем оригинал
}

int main() {
    int hero_x = 3;
    move_right(hero_x);
    std::println("после вызова: hero_x = {}", hero_x);
}
