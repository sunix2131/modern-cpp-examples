// Интерфейс модуля dice: что видно снаружи — помечено export.
export module dice;

import std;

#define DICE_DEBUG 1                    // макрос живет только внутри модуля

export namespace dice {

struct Roll {
    int sides;
    int value;
};

Roll roll(int sides, unsigned seed);    // только объявление — тело в dice.cpp
std::string describe(const Roll& r);

}  // namespace dice

// Без export: модуль пользуется сам, снаружи имени не видно.
int clamp_sides(int sides) {
    return std::clamp(sides, 2, 100);
}
