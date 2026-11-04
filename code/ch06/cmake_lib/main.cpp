// Программа, собранная из библиотеки dungeon_core и main.cpp.
#include "hero.h"

#include <print>

int main() {
    std::println("стартовое золото: {}", dungeon::start_gold(9, 5));
}
