// Копирование работает, но санитайзер недоволен.
#include <algorithm>
#include <print>

class Quiver {
public:
    explicit Quiver(int arrows) : count_{arrows}, arrows_{new int[arrows]{}} {}
    ~Quiver() { delete[] arrows_; }
    Quiver(const Quiver& other) : count_{other.count_}, arrows_{new int[other.count_]} {
        std::copy(other.arrows_, other.arrows_ + count_, arrows_);
    }
    Quiver& operator=(const Quiver& other) {
        if (this != &other) {
            count_ = other.count_;
            arrows_ = new int[count_];
            std::copy(other.arrows_, other.arrows_ + count_, arrows_);
        }
        return *this;
    }
    int count() const { return count_; }

private:
    int count_;
    int* arrows_;
};

int main() {
    Quiver hunter{10};
    Quiver archer{3};
    archer = hunter;
    std::println("у лучника {} стрел", archer.count());
}

// build: expect-sanitizer=address:detected_memory_leaks
