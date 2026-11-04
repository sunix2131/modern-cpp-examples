// Функции, которым не нужно владение, принимают ссылку, а не умный указатель.
#include <memory>
#include <print>
#include <string>

struct Monster {
    std::string name;
    int hp = 0;
};

void show(const Monster& m) {                  // только посмотреть
    std::println("{}: {} HP", m.name, m.hp);
}

void wound(Monster& m, int damage) {           // изменить, но не владеть
    m.hp = m.hp - damage;
}

void maybe_show(const Monster* m) {            // объекта может и не быть
    if (m != nullptr) {
        show(*m);
    } else {
        std::println("никого");
    }
}

int main() {
    auto boss = std::make_unique<Monster>(Monster{"тролль", 20});
    Monster rat{"крыса", 2};                   // те же функции годятся и для обычных объектов

    wound(*boss, 5);
    show(*boss);
    show(rat);
    maybe_show(boss.get());                    // get(): «посмотреть» без передачи владения
    boss.reset();
    maybe_show(boss.get());
}
