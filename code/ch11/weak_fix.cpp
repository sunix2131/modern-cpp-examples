// std::weak_ptr: знать о напарнике, но не владеть им.
#include <memory>
#include <print>
#include <string>

struct Adventurer {
    std::string name;
    std::weak_ptr<Adventurer> partner;                 // наблюдаем, а не владеем
    explicit Adventurer(const std::string& n) : name{n} {}
    ~Adventurer() { std::println("{} уходит домой", name); }

    void call_partner() const {
        if (std::shared_ptr<Adventurer> p = partner.lock()) {   // жив ли ещё?
            std::println("{} зовёт напарника: {}", name, p->name);
        } else {
            std::println("{}: напарника больше нет", name);
        }
    }
};

int main() {
    auto irma = std::make_shared<Adventurer>("Ирма");
    {
        auto tan = std::make_shared<Adventurer>("Тан");
        irma->partner = tan;
        tan->partner = irma;
        irma->call_partner();
        std::println("хозяев у Тана: {}", tan.use_count());
    }
    irma->call_partner();
}
