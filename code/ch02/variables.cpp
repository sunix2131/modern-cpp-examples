// Переменная — именованная коробка: тип, имя, значение.
#include <print>

int main() {
    int lives = 3;          // целое число
    double speed = 1.5;     // дробное число
    bool has_key = false;   // да или нет
    char rank = 'B';        // один символ

    std::println("Жизней: {}, скорость: {}, ключ: {}, ранг: {}", lives, speed, has_key, rank);

    lives = lives - 1;      // положить в коробку новое значение
    has_key = true;
    std::println("Жизней: {}, ключ: {}", lives, has_key);
}
