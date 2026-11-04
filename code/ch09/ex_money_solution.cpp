// Деньги в медяках со сложением и сравнением.
#include <compare>
#include <print>

class Money {
public:
    constexpr explicit Money(long long copper) : copper_{copper} {}

    long long gold() const { return copper_ / 100; }
    long long copper() const { return copper_ % 100; }

    Money& operator+=(Money other) {
        copper_ = copper_ + other.copper_;
        return *this;
    }
    auto operator<=>(const Money&) const = default;

private:
    long long copper_;          // 1 золотой = 100 медяков; целые — без ошибок округления
};

Money operator+(Money a, Money b) {
    a += b;
    return a;
}

int main() {
    Money wallet{250};
    Money sword_price{1'200};
    wallet += Money{75};
    Money loot = wallet + Money{1'000};
    std::println("кошелёк: {} з {} м", wallet.gold(), wallet.copper());
    std::println("с добычей: {} з {} м", loot.gold(), loot.copper());
    std::println("хватает на меч? {}", loot >= sword_price);
    std::println("ровно 13 з 25 м? {}", loot == Money{1'325});
}
