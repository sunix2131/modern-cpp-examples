// std::scoped_lock берёт несколько мьютексов сразу — без взаимоблокировки.
#include <mutex>
#include <print>
#include <thread>

struct Chest {
    int gold = 100;
    std::mutex m;
};

void transfer(Chest& from, Chest& to, int amount) {
    std::scoped_lock lock{from.m, to.m};    // оба ключа — «одним движением»
    from.gold -= amount;
    to.gold += amount;
}

int main() {
    Chest left, right;
    {
        std::jthread a{[&] { for (int i = 0; i < 100'000; ++i) transfer(left, right, 1); }};
        std::jthread b{[&] { for (int i = 0; i < 100'000; ++i) transfer(right, left, 1); }};
    }
    std::println("слева {}, справа {}, всего {}", left.gold, right.gold, left.gold + right.gold);
}

// build: sanitize=thread
