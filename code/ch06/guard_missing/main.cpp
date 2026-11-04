// rules.h попадает в main.cpp дважды — напрямую и через hero.h.
#include "rules.h"
#include "hero.h"

int main() {
    return start_hp - max_hp;
}

// build: expect-error
