// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <memory>
#include <print>

class Base {
public:
    Base() { std::print("B "); }
    virtual ~Base() { std::print("~B "); }
    virtual void hello() const { std::print("base "); }
    void plain() const { std::print("plain-base "); }
};

class Derived : public Base {
public:
    Derived() { std::print("D "); }
    ~Derived() override { std::print("~D "); }
    void hello() const override { std::print("derived "); }
    void plain() const { std::print("plain-derived "); }
};

int main() {
    std::unique_ptr<Base> p = std::make_unique<Derived>();
    p->hello();
    p->plain();
    Derived d;
    Base& r = d;
    r.hello();
    std::print("| ");
}
