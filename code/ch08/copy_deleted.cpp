// = delete запрещает копировать объект, владеющий ресурсом.
class Chest {
public:
    explicit Chest(int gold) : gold_{new int{gold}} {}
    ~Chest() { delete gold_; }
    Chest(const Chest&) = delete;              // копировать нельзя
    Chest& operator=(const Chest&) = delete;   // и присваивать копией тоже
    int gold() const { return *gold_; }
private:
    int* gold_;
};

int main() {
    Chest first{25};
    Chest second = first;   // так нельзя: копирование запрещено
    return second.gold();
}

// build: expect-error
