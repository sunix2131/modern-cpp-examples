// С explicit случайное преобразование не пройдёт.
class Gold {
public:
    explicit Gold(int amount) : amount_{amount} {}
    int amount() const { return amount_; }
private:
    int amount_;
};

void pay(Gold price) { (void)price; }

int main() {
    pay(Gold{30});   // так можно
    pay(42);         // так нельзя: int не превращается в Gold сам
}

// build: expect-error
