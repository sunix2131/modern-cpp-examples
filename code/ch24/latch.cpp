// std::latch — «ждём, пока все трое отметятся».
#include <array>
#include <latch>
#include <print>
#include <thread>
#include <vector>

int main() {
    constexpr int scouts = 3;
    std::array<int, scouts> found{};        // каждый пишет только в свою ячейку
    std::latch all_back{scouts};

    std::vector<std::jthread> team;
    for (int i = 0; i < scouts; ++i) {
        team.emplace_back([&, i] {
            found[static_cast<std::size_t>(i)] = (i + 1) * 10;   // разведал
            all_back.count_down();                                // отметился
        });
    }
    all_back.wait();                        // ждём всех троих
    std::println("разведчики вернулись: {}", found);
}

// build: sanitize=thread
