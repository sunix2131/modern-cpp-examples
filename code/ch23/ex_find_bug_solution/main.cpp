// Решение «Найди ошибку».
import std;
import combat;                          // hero и monster пришли вместе с ним

int main() {
    Hero h;
    Monster m;
    hit(h, m);
    hit(m, h);
    std::println("герой {}, монстр {}", h.hp, m.hp);
}
