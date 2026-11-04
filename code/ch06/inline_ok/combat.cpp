// combat.cpp пользуется damage и общим счётчиком total_hits.
#include "damage.h"

int hit(int attack) {
    total_hits = total_hits + 1;
    return damage(attack, 2);
}
