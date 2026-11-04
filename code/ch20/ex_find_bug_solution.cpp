// Уточнить концепт.
#include <concepts>
#include <print>

template <typename T>
concept DamageAmount = std::integral<T> && !std::same_as<T, bool> && !std::same_as<T, char>;

int apply_damage(int hp, DamageAmount auto damage) {
    return hp - damage;
}

int main() {
    std::println("{}", apply_damage(10, 3));
    std::println("{}", apply_damage(10, 3L));
    static_assert(!DamageAmount<bool>);
    static_assert(!DamageAmount<char>);
}
