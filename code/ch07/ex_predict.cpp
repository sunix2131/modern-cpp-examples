// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <print>

struct Counter {
    int value = 10;
    int step = 1;

    void tick() { value = value + step; }
    Counter twice() const { return Counter{value * 2, step}; }
};

int main() {
    Counter a;
    Counter b{5};
    Counter c{.value = 1, .step = 5};
    a.tick();
    b.tick();
    c.tick();
    Counter d = c.twice();
    d.tick();
    std::println("{} {} {} {}", a.value, b.value, c.value, d.value);
}
