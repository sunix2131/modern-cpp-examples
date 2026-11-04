// std::unique_ptr: единственный хозяин объекта на куче.
#include <memory>
#include <print>
#include <string>

struct Monster {
    std::string name;
    int hp;
    Monster(const std::string& n, int h) : name{n}, hp{h} { std::println("  появился: {}", name); }
    ~Monster() { std::println("  исчез: {}", name); }
};

int main() {
    std::println("вход в пещеру");
    {
        std::unique_ptr<Monster> goblin = std::make_unique<Monster>("гоблин", 6);
        goblin->hp = goblin->hp - 2;                   // -> как у обычного указателя
        std::println("  {}: осталось {} HP", (*goblin).name, goblin->hp);

        auto rat = std::make_unique<Monster>("крыса", 2);
        rat.reset();                                   // удалить досрочно
        std::println("  крыса удалена? {}", rat == nullptr);
    }                                                  // goblin удаляется сам
    std::println("выход из пещеры");
}
