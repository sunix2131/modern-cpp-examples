// main знает только заголовок.
#include "heal.h"

#include <print>

int main() {
    std::println("HP: {}", dungeon::heal(7, 5, 10));
}
