// Абстрактный класс: интерфейс без реализации.
#include <memory>
#include <print>
#include <string>
#include <vector>

class Spell {                                        // «интерфейс» заклинания
public:
    virtual ~Spell() = default;
    virtual std::string name() const = 0;            // = 0: чисто виртуальная функция
    virtual int cast(int target_hp) const = 0;       // вернет новое здоровье цели
};

class Fireball : public Spell {
public:
    std::string name() const override { return "огненный шар"; }
    int cast(int target_hp) const override { return target_hp - 7; }
};

class Heal : public Spell {
public:
    std::string name() const override { return "исцеление"; }
    int cast(int target_hp) const override { return target_hp + 5; }
};

int main() {
    std::vector<std::unique_ptr<Spell>> book;
    book.push_back(std::make_unique<Fireball>());
    book.push_back(std::make_unique<Heal>());

    int hp = 10;
    for (const auto& spell : book) {
        hp = spell->cast(hp);
        std::println("{}: здоровье {}", spell->name(), hp);
    }
}
