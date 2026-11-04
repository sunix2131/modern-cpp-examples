// И main.cpp включает damage.h — второе определение damage.
#include "damage.h"

int hit(int attack);

int main() {
    return damage(5, 3) + hit(4);
}

// build: expect-error
