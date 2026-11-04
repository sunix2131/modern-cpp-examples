// Бесконечная очередь ходов отряда.
#include <generator>
#include <print>
#include <ranges>
#include <string>
#include <vector>

std::generator<const std::string&> turns(std::vector<std::string> party) {   // по значению!
    if (party.empty()) {
        co_return;                          // некому ходить — генератор сразу пуст
    }
    while (true) {
        for (const std::string& name : party) {
            co_yield name;
        }
    }
}

int main() {
    for (const auto& [round, name] : turns({"Арья", "Борис", "Карл"}) | std::views::take(7)
                                     | std::views::enumerate) {
        std::println("ход {}: {}", round + 1, name);
    }
    std::println("пустой отряд: {} ходов", std::ranges::distance(turns({})));
}
