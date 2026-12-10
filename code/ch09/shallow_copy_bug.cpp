// Копия по умолчанию копирует указатель, а не то, на что он указывает.
#include <print>

class Backpack {
public:
    explicit Backpack(int size) : size_{size}, slots_{new int[size]{}} {}
    ~Backpack() { delete[] slots_; }

    void put(int slot, int item) { slots_[slot] = item; }
    int get(int slot) const { return slots_[slot]; }

private:
    int size_;
    int* slots_;
};

int main() {
    Backpack mine{3};
    mine.put(0, 7);
    Backpack yours = mine;          // так нельзя: оба рюкзака смотрят в одни ячейки
    yours.put(0, 99);
    std::println("в моем рюкзаке: {}", mine.get(0));   // 99 — а я не клал!
}   // и оба деструктора делают delete[] одного и того же

// build: expect-sanitizer=address:double-free
