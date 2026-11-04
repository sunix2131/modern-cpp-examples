// Раздел модуля bestiary: летучие мыши (упражнение 23.3).
export module bestiary:bat;

import std;

export namespace bestiary {

struct Bat {
    int hp = 2;
    int damage = 1;
    std::string_view name() const { return "летучая мышь"; }
};

}  // namespace bestiary
