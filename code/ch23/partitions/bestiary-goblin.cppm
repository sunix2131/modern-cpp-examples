// Раздел модуля bestiary: гоблины. Снаружи его импортируют только через bestiary.
export module bestiary:goblin;

import std;

export namespace bestiary {

struct Goblin {
    int hp = 7;
    int damage = 2;
    std::string_view name() const { return "гоблин"; }
};

}  // namespace bestiary
