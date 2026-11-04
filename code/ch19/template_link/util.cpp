// …а тело — здесь, где никто не попросил версию для int.
#include "util.h"

template <typename T>
T clamp_to(T value, T low, T high) {
    return value < low ? low : (high < value ? high : value);
}
