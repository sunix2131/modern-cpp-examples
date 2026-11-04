// override ловит опечатку в сигнатуре.
struct Creature {
    virtual ~Creature() = default;
    virtual void act(int turn) const {}
};

struct Goblin : Creature {
    void act(long turn) const override {}    // long вместо int: это новая функция
};

int main() {
    Goblin g;
    g.act(1);
}

// build: expect-error
