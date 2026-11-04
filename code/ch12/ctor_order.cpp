// Порядок жизни: база строится первой и умирает последней.
#include <print>

class Creature {
public:
    Creature() {
        std::println("+ Creature");
        speak();                                     // виртуальный вызов из конструктора
    }
    virtual ~Creature() { std::println("- Creature"); }
    virtual void speak() const { std::println("  (существо молчит)"); }
};

class Goblin : public Creature {
public:
    Goblin() { std::println("+ Goblin"); }
    ~Goblin() override { std::println("- Goblin"); }
    void speak() const override { std::println("  Грр!"); }
};

int main() {
    Goblin g;
    g.speak();
}
