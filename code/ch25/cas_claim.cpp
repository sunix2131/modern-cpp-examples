// compare_exchange — проверить и занять одним неделимым действием.
#include <atomic>
#include <latch>
#include <print>
#include <thread>

int main() {
    int double_wins = 0;
    for (int round = 0; round < 20'000; ++round) {
        std::atomic<int> owner{0};
        std::atomic<int> winners{0};
        std::latch start{2};
        auto try_take = [&](int who) {
            start.arrive_and_wait();
            int expected = 0;
            if (owner.compare_exchange_strong(expected, who)) {   // «если ничей — мой»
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

// build: sanitize=thread
