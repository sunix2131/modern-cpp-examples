// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <print>

struct Coin {
    int value = 1;

    Coin() = default;
    Coin(const Coin& other) : value{other.value} { copies = copies + 1; }
    Coin& operator=(const Coin& other) {
        value = other.value;
        assigns = assigns + 1;
        return *this;
    }
    static inline int copies = 0;
    static inline int assigns = 0;
};

Coin pass(Coin c) { return c; }

int main() {
    Coin a;
    Coin b = a;
    Coin c;
    c = a;
    Coin d = pass(a);
    const Coin& e = a;
    Coin f{e};
    std::println("копий: {}, присваиваний: {}", Coin::copies, Coin::assigns);
    std::println("монет: {}", b.value + c.value + d.value + f.value);
}
