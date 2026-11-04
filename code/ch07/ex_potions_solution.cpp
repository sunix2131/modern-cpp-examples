// Зелья с инвариантом «не больше трёх».
#include <print>

class Hero {
public:
    explicit Hero(int max_hp) : max_hp_{max_hp > 0 ? max_hp : 1}, hp_{max_hp_} {}

    int hp() const { return hp_; }
    int potions() const { return potions_; }

    void take_damage(int amount) {
        hp_ = hp_ - amount;
        if (hp_ < 0) {
            hp_ = 0;
        }
    }

    bool add_potion() {
        if (potions_ >= max_potions) {
            return false;               // сумка полна — инвариант не нарушаем
        }
        potions_ = potions_ + 1;
        return true;
    }

    bool drink() {
        if (potions_ == 0) {
            return false;
        }
        potions_ = potions_ - 1;
        hp_ = hp_ + 5 > max_hp_ ? max_hp_ : hp_ + 5;
        return true;
    }

private:
    static constexpr int max_potions = 3;   // одна константа на весь класс
    int max_hp_;
    int hp_;
    int potions_ = 0;
};

int main() {
    Hero hero{10};
    for (int i = 0; i < 5; ++i) {
        std::print("{} ", hero.add_potion());
    }
    std::println("-> зелий {}", hero.potions());
    hero.take_damage(8);
    hero.drink();
    std::println("после зелья: HP {}, зелий {}", hero.hp(), hero.potions());
}
