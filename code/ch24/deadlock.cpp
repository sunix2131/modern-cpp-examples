// Ловушка: два потока берут два ключа в разном порядке — и ждут друг друга вечно.
// Программа может зависнуть, поэтому build_all ее только собирает.
#include <mutex>
#include <print>
#include <thread>

struct Chest {
    int gold = 100;
    std::mutex m;
};

void transfer(Chest& from, Chest& to, int amount) {
    std::lock_guard lock_from{from.m};      // первый ключ
    std::lock_guard lock_to{to.m};          // второй ключ — а его держит другой поток?
    from.gold -= amount;
    to.gold += amount;
}

int main() {
    Chest left, right;
    {
        std::jthread a{[&] { for (int i = 0; i < 100'000; ++i) transfer(left, right, 1); }};
        std::jthread b{[&] { for (int i = 0; i < 100'000; ++i) transfer(right, left, 1); }};
    }
    std::println("слева {}, справа {}", left.gold, right.gold);
}

// build: no-run
