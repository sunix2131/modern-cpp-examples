// class с инвариантом: 0 <= current <= max всегда.
#include <print>

class Health {
public:
    explicit Health(int max) : max_{max > 0 ? max : 1}, current_{max_} {}

    void damage(int amount) {
        current_ = current_ - amount;
        if (current_ < 0) {
            current_ = 0;
        }
    }

    void heal(int amount) {
        current_ = current_ + amount;
        if (current_ > max_) {
            current_ = max_;
        }
    }

    int current() const { return current_; }
    int max() const { return max_; }
    bool alive() const { return current_ > 0; }

private:
    int max_;        // объявлены в этом порядке —
    int current_;    // и инициализируются в этом же порядке
};

int main() {
    Health hp{10};
    hp.heal(500);
    std::println("после лечения: {}/{}", hp.current(), hp.max());
    hp.damage(25);
    std::println("после удара: {}/{}, жив: {}", hp.current(), hp.max(), hp.alive());
}
