// Проект не собирается. Почему?
import std;
import hero;
import monster;

int main() {
    Hero h;
    Monster m;
    h.hit(m);
    m.hit(h);
    std::println("герой {}, монстр {}", h.hp, m.hp);
}
