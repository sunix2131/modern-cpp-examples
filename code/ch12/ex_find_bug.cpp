// Крыса почему-то не пищит.
#include <memory>
#include <print>
#include <string>
#include <vector>

class Monster {
public:
    virtual ~Monster() = default;
    virtual std::string sound() const { return "..."; }
};

class Goblin : public Monster {
public:
    std::string sound() const override { return "Грр!"; }
};

class Rat : public Monster {
public:
    virtual std::string sound() { return "Пи-пи!"; }
};

int main() {
    std::vector<std::unique_ptr<Monster>> cave;
    cave.push_back(std::make_unique<Goblin>());
    cave.push_back(std::make_unique<Rat>());
    for (const auto& m : cave) {
        std::println("{}", m->sound());
    }
}

// build: expect-warning
