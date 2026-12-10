// combat.cpp включает damage.h — получает свое определение damage.
#include "damage.h"

int hit(int attack) {
    return damage(attack, 2);
}
