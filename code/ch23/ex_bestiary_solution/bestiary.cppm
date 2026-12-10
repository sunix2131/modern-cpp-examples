// Третий раздел и суммарное здоровье стаи.
export module bestiary;

export import :goblin;
export import :rat;
export import :bat;                     // новый раздел — одна строка здесь и одна в CMakeLists

import std;

export namespace bestiary {

inline std::string card(const auto& beast) {
    return std::format("{} (HP {}, урон {})", beast.name(), beast.hp, beast.damage);
}

int total_hp(const auto&... beasts) {   // свертка из главы 22; шаблон — тело в интерфейсе
    return (0 + ... + beasts.hp);
}

}  // namespace bestiary
