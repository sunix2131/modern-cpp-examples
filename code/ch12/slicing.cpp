// Срезка — копия по значению теряет «наследника».
#include <print>
#include <string>

class Creature {
public:
    explicit Creature(const std::string& name) : name_{name} {}
    virtual ~Creature() = default;
    virtual std::string describe() const { return "существо " + name_; }
    const std::string& name() const { return name_; }
private:
    std::string name_;
};

class Goblin : public Creature {
public:
    Goblin() : Creature{"Грых"} {}
    std::string describe() const override { return "гоблин " + name() + " с дубиной"; }
};

void by_ref(const Creature& c) { std::println("по ссылке:   {}", c.describe()); }
void by_value(Creature c) { std::println("по значению: {}", c.describe()); }   // срезка

int main() {
    Goblin g;
    by_ref(g);
    by_value(g);
    Creature copy = g;                               // и здесь срезка
    std::println("копия:       {}", copy.describe());
}
