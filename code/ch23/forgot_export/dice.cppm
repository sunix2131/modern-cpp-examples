// Ловушка: функцию забыли пометить export.
export module dice;

namespace dice {

int roll(int sides, unsigned seed) {    // нет export — снаружи модуля её не видно
    return static_cast<int>(seed % static_cast<unsigned>(sides)) + 1;
}

}  // namespace dice
