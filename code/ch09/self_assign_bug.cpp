// Присваивание самому себе в наивном operator=.
#include <algorithm>
#include <print>

class Backpack {
public:
    explicit Backpack(int size) : size_{size}, slots_{new int[size]{}} {}
    ~Backpack() { delete[] slots_; }
    Backpack(const Backpack& other) : size_{other.size_}, slots_{new int[other.size_]} {
        std::copy(other.slots_, other.slots_ + size_, slots_);
    }

    Backpack& operator=(const Backpack& other) {
        delete[] slots_;                                // так нельзя: а если other — это мы?
        int* fresh = new int[other.size_];
        std::copy(other.slots_, other.slots_ + other.size_, fresh);   // читаем удаленное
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
    Backpack& same = mine;          // в настоящем коде это бывает через ссылки и индексы
    mine = same;
    std::println("{}", mine.get(0));
}

// build: expect-sanitizer=address:heap-use-after-free
