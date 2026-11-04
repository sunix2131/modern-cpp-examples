// Журнал боёв конвейером.
#include <format>
#include <print>
#include <ranges>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> log{"вход", "бой: крыса", "сундук", "бой: гоблин",
                                 "бой: тролль", "бой: дракон", "выход"};

    auto fights = std::views::enumerate(log)
        | std::views::filter([](const auto& entry) { return std::get<1>(entry).starts_with("бой"); })
        | std::views::transform([](const auto& entry) {
              const auto& [i, line] = entry;
              return std::format("{}: {}", i + 1, line);
          })
        | std::views::take(3)
        | std::ranges::to<std::vector>();

    for (const std::string& line : fights) {
        std::println("{}", line);
    }
}
