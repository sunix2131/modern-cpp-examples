// Копия RAII-объекта — и ресурс освобождается дважды.
#include <print>

class Chest {
public:
    explicit Chest(int gold) : gold_{new int{gold}} {}
    ~Chest() { delete gold_; }                // сундук сам убирает свое золото
    int gold() const { return *gold_; }
private:
    int* gold_;
};

int main() {
    Chest first{25};
    Chest second = first;     // так нельзя: копия скопировала указатель, а не золото
    std::println("{} {}", first.gold(), second.gold());
}   // оба деструктора удалят одно и то же место

// build: expect-sanitizer=address:double-free
