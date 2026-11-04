// Свой helper в main.cpp не конфликтует с helper из loot.cpp.
#include <print>

int chest_gold();

namespace {
int helper() { return 100; }
}  // namespace

int main() {
    std::println("helper здесь: {}, сундук: {}", helper(), chest_gold());
}
