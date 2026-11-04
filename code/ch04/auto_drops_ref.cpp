// auto отбрасывает & и const — получается копия.
#include <print>
#include <type_traits>

int main() {
    int hp = 10;
    int& health = hp;

    auto copy = health;          // auto → int: это КОПИЯ, а не ссылка
    auto& alias = health;        // auto& → int&: ссылка
    copy = 1;
    alias = 7;
    std::println("hp = {}, copy = {}", hp, copy);

    const int max_hp = 20;
    auto m = max_hp;             // const тоже отброшен: m — обычный int
    static_assert(std::is_same_v<decltype(copy), int>);
    static_assert(std::is_same_v<decltype(alias), int&>);
    static_assert(std::is_same_v<decltype(m), int>);
    m = m + 1;
    std::println("m = {}", m);
}
