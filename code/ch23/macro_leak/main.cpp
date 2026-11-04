// Ловушка: макрос из чужого заголовка ломает наш собственный код.
#include "old_dice.h"

#include <print>

struct Dice {
    int sides = 6;
    int roll(int seed) const {          // препроцессор подставит сюда макрос roll(...)
        return seed % sides + 1;
    }
};

int main() {
    Dice d;
    std::println("{}", d.roll(17));
}

// build: expect-error
