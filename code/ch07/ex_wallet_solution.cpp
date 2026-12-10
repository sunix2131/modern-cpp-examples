// Кошелек, в котором не бывает минуса.
#include <print>

class Wallet {
public:
    explicit Wallet(int start) : gold_{start > 0 ? start : 0} {}

    int gold() const { return gold_; }

    void earn(int amount) {
        if (amount > 0) {
            gold_ = gold_ + amount;
        }
    }

    bool spend(int amount) {
        if (amount < 0 || amount > gold_) {
            return false;
        }
        gold_ = gold_ - amount;
        return true;
    }

private:
    int gold_;
};

int main() {
    Wallet wallet{-50};                 // минус не пройдет: станет 0
    wallet.earn(30);
    bool sword = wallet.spend(25);
    bool shield = wallet.spend(25);
    std::println("меч {}, щит {}, осталось {}", sword, shield, wallet.gold());
}
