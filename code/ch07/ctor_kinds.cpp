// Виды конструкторов: по умолчанию, обычный, делегирующий.
#include <print>
#include <string>

class Monster {
public:
    Monster() = default;                              // «как обычно»: поля — из значений по умолчанию

    Monster(const std::string& name, int hp)          // основной конструктор
        : name_{name}, hp_{hp > 0 ? hp : 1} {}

    explicit Monster(const std::string& name)         // делегирующий: передаёт работу основному
        : Monster{name, 5} {}

    void show() const { std::println("{}: HP {}", name_, hp_); }

private:
    std::string name_ = "безымянный";
    int hp_ = 1;
};

int main() {
    Monster nobody;
    Monster slime{"Слизень"};
    Monster dragon{"Дракон", 120};
    nobody.show();
    slime.show();
    dragon.show();
}
