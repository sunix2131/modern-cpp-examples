// Старый заголовок «на скорую руку»: макрос вместо функции.
#pragma once

#include <cstdlib>

#define roll(sides) (std::rand() % (sides) + 1)
