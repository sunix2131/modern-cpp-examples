// Удаление через указатель на базу без виртуального деструктора.
#include <memory>
#include <print>
#include <string>

struct Creature {
    ~Creature() { std::println("~Creature"); }       // так нельзя: не virtual
    virtual void act() const {}
};

struct Dragon : Creature {
    std::string hoard = "гора золота, которую никто не освободит";
    ~Dragon() { std::println("~Dragon"); }
};

int main() {
    std::unique_ptr<Creature> c = std::make_unique<Dragon>();
}   // вызовется только ~Creature: деструктор Dragon и его строка пропущены

// build: expect-sanitizer=address:new-delete-type-mismatch
