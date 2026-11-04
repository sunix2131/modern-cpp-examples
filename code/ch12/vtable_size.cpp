// Цена виртуальности: в объекте появляется скрытый указатель vptr.
#include <print>

struct Plain {
    int hp = 0;
    void act() const {}
};

struct Virtual {
    int hp = 0;
    virtual void act() const {}
    virtual ~Virtual() = default;
};

int main() {
    std::println("sizeof(Plain)   = {}", sizeof(Plain));
    std::println("sizeof(Virtual) = {}", sizeof(Virtual));
    std::println("sizeof(void*)   = {}", sizeof(void*));
}
