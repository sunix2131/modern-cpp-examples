// Раздел модуля bestiary: крысы.
export module bestiary:rat;

import std;

export namespace bestiary {

struct Rat {
    int hp = 3;
    int damage = 1;
    std::string_view name() const { return "крыса"; }
};

}  // namespace bestiary
