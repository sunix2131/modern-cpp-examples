// virtual + override: вызывается версия настоящего типа объекта.
#include <memory>
#include <print>
#include <vector>

class Creature {
public:
    virtual ~Creature() = default;
    virtual void act() const { std::println("существо стоит"); }
};

class Goblin : public Creature {
public:
    void act() const override { std::println("гоблин кусается"); }
};

class Bat : public Creature {
public:
    void act() const override { std::println("летучая мышь улетает"); }
};

class Stone : public Creature {};                    // act не заменен — будет версия базы

void turn(const Creature& c) {
    c.act();                                         // какой act? решится во время работы
}

int main() {
    std::vector<std::unique_ptr<Creature>> cave;
    cave.push_back(std::make_unique<Goblin>());
    cave.push_back(std::make_unique<Bat>());
    cave.push_back(std::make_unique<Stone>());
    for (const auto& c : cave) {
        turn(*c);
    }
}
