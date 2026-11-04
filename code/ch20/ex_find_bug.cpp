// Концепт пропускает то, что не должен.
#include <concepts>
#include <print>

int apply_damage(int hp, std::integral auto damage) {
    return hp - damage;
}

int main() {
    std::println("{}", apply_damage(10, 3));
    bool critical = true;
    std::println("{}", apply_damage(10, critical));     // хотели «крит», получили урон 1
    std::println("{}", apply_damage(10, 'A'));          // а это урон 65
}
