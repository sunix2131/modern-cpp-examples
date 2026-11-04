// Таблица и проверка её свойств при компиляции.
#include <array>
#include <print>

constexpr int levels = 10;

constexpr std::array<int, levels> make_hp_table() {
    std::array<int, levels> hp{};
    hp[0] = 10;
    for (std::size_t i = 1; i < hp.size(); ++i) {
        hp[i] = hp[i - 1] + hp[i - 1] / 5 + 2;      // +20% и ещё 2
    }
    return hp;
}

constexpr auto hp_table = make_hp_table();

constexpr bool strictly_growing(const std::array<int, levels>& t) {
    for (std::size_t i = 1; i < t.size(); ++i) {
        if (t[i] <= t[i - 1]) {
            return false;
        }
    }
    return true;
}

static_assert(strictly_growing(hp_table), "здоровье должно расти с уровнем");
static_assert(hp_table.back() < 100, "на 10-м уровне — меньше 100 HP");

int main() {
    for (int hp : hp_table) {
        std::print("{} ", hp);
    }
    std::println();
}
