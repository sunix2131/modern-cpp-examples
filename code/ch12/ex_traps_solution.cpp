// Ловушки за общим интерфейсом.
#include <memory>
#include <print>
#include <string>
#include <vector>

class Trap {
public:
    virtual ~Trap() = default;
    virtual std::string name() const = 0;
    virtual int trigger(int hp) = 0;              // вернёт здоровье после срабатывания
};

class SpikeTrap final : public Trap {
public:
    std::string name() const override { return "шипы"; }
    int trigger(int hp) override { return hp - 4; }
};

class PoisonTrap final : public Trap {
public:
    std::string name() const override { return "яд"; }
    int trigger(int hp) override {
        dose_ = dose_ + 1;                        // каждый раз жжёт сильнее
        return hp - dose_;
    }

private:
    int dose_ = 0;
};

class RustyTrap final : public Trap {
public:
    std::string name() const override { return "ржавый капкан"; }
    int trigger(int hp) override {
        if (broken_) {
            return hp;
        }
        broken_ = true;                           // срабатывает один раз
        return hp - 6;
    }

private:
    bool broken_ = false;
};

int main() {
    std::vector<std::unique_ptr<Trap>> corridor;
    corridor.push_back(std::make_unique<SpikeTrap>());
    corridor.push_back(std::make_unique<PoisonTrap>());
    corridor.push_back(std::make_unique<RustyTrap>());

    int hp = 30;
    for (int round = 1; round <= 2; ++round) {
        for (const auto& trap : corridor) {
            hp = trap->trigger(hp);
            std::println("раунд {}, {}: здоровье {}", round, trap->name(), hp);
        }
    }
}
