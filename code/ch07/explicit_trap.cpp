// Конструктор с одним параметром без explicit — неявное преобразование.
#include <print>

class Gold {
public:
    Gold(int amount) : amount_{amount} {}     // без explicit
    int amount() const { return amount_; }
private:
    int amount_;
};

void pay(Gold price) {
    std::println("заплачено {} золотых", price.amount());
}

int main() {
    pay(Gold{30});   // так задумано
    pay(42);         // а так — случайно: 42 молча превратилось в Gold
}
