// Глубокая копия: свой конструктор копирования и свое присваивание.
#include <algorithm>
#include <print>

class Backpack {
public:
    explicit Backpack(int size) : size_{size}, slots_{new int[size]{}} {}
    ~Backpack() { delete[] slots_; }

    Backpack(const Backpack& other)                     // новый рюкзак — новые ячейки
        : size_{other.size_}, slots_{new int[other.size_]} {
        std::copy(other.slots_, other.slots_ + size_, slots_);
    }

    Backpack& operator=(const Backpack& other) {
        if (this == &other) {                           // b = b; — ничего не делать
            return *this;
        }
        int* fresh = new int[other.size_];              // сначала взять новое…
        std::copy(other.slots_, other.slots_ + other.size_, fresh);
        delete[] slots_;                                // …потом отдать старое
        slots_ = fresh;
        size_ = other.size_;
        return *this;
    }

    void put(int slot, int item) { slots_[slot] = item; }
    int get(int slot) const { return slots_[slot]; }

private:
    int size_;
    int* slots_;
};

int main() {
    Backpack mine{3};
    mine.put(0, 7);
    Backpack yours = mine;          // конструктор копирования
    yours.put(0, 99);
    std::println("мой: {}, твой: {}", mine.get(0), yours.get(0));

    Backpack spare{5};
    spare = mine;                   // копирующее присваивание
    mine.put(0, 1);
    std::println("мой: {}, запасной: {}", mine.get(0), spare.get(0));
}
