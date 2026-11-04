// Открытые поля не защищают правила: здоровье больше максимума.
#include <print>

struct Health {
    int max = 10;
    int current = 10;
};

int main() {
    Health hero_hp;
    hero_hp.current = hero_hp.current + 500;   // никто не помешал
    hero_hp.max = -3;                          // и это тоже
    std::println("HP {}/{} — так не бывает, но структура не возражает",
                 hero_hp.current, hero_hp.max);
}
