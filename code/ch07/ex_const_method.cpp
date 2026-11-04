// Почему не собирается?
class Hero {
public:
    int hp() const {
        reads_ = reads_ + 1;    // хотим посчитать, сколько раз смотрели на hp
        return hp_;
    }
private:
    int hp_ = 10;
    int reads_ = 0;
};

int main() {
    Hero hero;
    return hero.hp();
}

// build: expect-error
