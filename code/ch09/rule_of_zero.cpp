// Правило нуля: поля сами умеют копироваться — значит, и класс умеет.
#include <print>
#include <string>
#include <vector>

class Backpack {
public:
    explicit Backpack(int size) : slots_(size) {}     // size нулей (о круглых скобках — в главе 5)

    void put(int slot, int item) { slots_[slot] = item; }
    int get(int slot) const { return slots_[slot]; }

private:
    std::string owner_ = "герой";
    std::vector<int> slots_;                           // ни деструктора, ни копирования не пишем
};

int main() {
    Backpack mine{3};
    mine.put(0, 7);
    Backpack yours = mine;         // глубокая копия «бесплатно»: копируется каждое поле
    yours.put(0, 99);
    Backpack spare{1};
    spare = mine;
    std::println("мой: {}, твой: {}, запасной: {}", mine.get(0), yours.get(0), spare.get(0));
}
