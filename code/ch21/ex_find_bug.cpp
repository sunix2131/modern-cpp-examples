// Почему таблицу нельзя посчитать при компиляции?
#include <array>

int base_damage(int level) {
    return 3 + level * 2;
}

constexpr std::array<int, 5> make_damage() {
    std::array<int, 5> table{};
    for (int i = 0; i < 5; ++i) {
        table[static_cast<std::size_t>(i)] = base_damage(i + 1);
    }
    return table;
}

constexpr auto damage = make_damage();

int main() {
    return damage[4];
}

// build: expect-error
