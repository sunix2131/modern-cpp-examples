// Главный интерфейс модуля bestiary: собирает разделы и выставляет их наружу.
export module bestiary;

export import :goblin;                  // всё экспортированное из раздела — тоже наружу
export import :rat;

import std;

export namespace bestiary {

inline std::string card(const auto& beast) {   // карточка любого зверя из разделов
    return std::format("{} (HP {}, урон {})", beast.name(), beast.hp, beast.damage);
}

}  // namespace bestiary
