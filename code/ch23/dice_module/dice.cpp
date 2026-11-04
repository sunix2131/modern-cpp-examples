// Реализация модуля dice: «module dice;» без export — видит всё из интерфейса.
module dice;

import std;

namespace dice {

Roll roll(int sides, unsigned seed) {
    int s = clamp_sides(sides);         // неэкспортированная функция здесь доступна
    std::mt19937 gen{seed};             // mt19937 выдаёт одно и то же в любой библиотеке
    int value = static_cast<int>(gen() % static_cast<unsigned>(s)) + 1;
    return {s, value};
}

std::string describe(const Roll& r) {
    return std::format("d{}: выпало {}", r.sides, r.value);
}

}  // namespace dice
