// Где что живёт: статическая память, стек и куча.
#include <memory>
#include <print>

int total_games = 0;                    // статическая память: живёт всю программу

int main() {
    int hp = 10;                                    // стек
    auto gold = std::make_unique<int>(25);          // куча (подробно — в главе 11)
    static int launches = 0;                        // тоже статическая память

    std::println("статическая: total_games {}", static_cast<const void*>(&total_games));
    std::println("статическая: launches    {}", static_cast<const void*>(&launches));
    std::println("куча:        *gold       {}", static_cast<const void*>(gold.get()));
    std::println("стек:        hp          {}", static_cast<const void*>(&hp));
}

// build: output-varies
