// Ловушка: два атомарных действия подряд — ещё не одно атомарное действие.
// Сундук должен достаться одному, но иногда «побеждают» оба.
#include <atomic>
#include <latch>
#include <print>
#include <thread>

int main() {
    int double_wins = 0;
    for (int round = 0; round < 20'000; ++round) {
        std::atomic<int> owner{0};          // 0 — сундук ничей
        std::atomic<int> winners{0};
        std::latch start{2};
        auto try_take = [&](int who) {
            start.arrive_and_wait();        // стартуем одновременно
            if (owner.load() == 0) {        // проверили...
                owner.store(who);           // ...и только потом заняли
                ++winners;
            }
        };
        {
            std::jthread a{try_take, 1};
            std::jthread b{try_take, 2};
        }
        if (winners.load() == 2) {
            ++double_wins;
        }
    }
    std::println("раундов, где сундук взяли оба: {} из 20000", double_wins);
}

// build: output-varies
