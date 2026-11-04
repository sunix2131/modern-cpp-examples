// enum class: набор именованных вариантов вместо «магических» символов.
#include <print>
#include <utility>

enum class Cell { Wall, Floor, Chest, Goblin, Exit };

Cell to_cell(char c) {
    switch (c) {
        case '#': return Cell::Wall;
        case '$': return Cell::Chest;
        case 'g': return Cell::Goblin;
        case '>': return Cell::Exit;
        default:  return Cell::Floor;
    }
}

const char* describe(Cell cell) {
    switch (cell) {
        using enum Cell;                 // C++20: внутри можно без «Cell::»
        case Wall:   return "стена";
        case Floor:  return "пол";
        case Chest:  return "сундук";
        case Goblin: return "гоблин";
        case Exit:   return "выход";
    }
    return "?";
}

int main() {
    for (char c : {'#', ' ', '$', 'g', '>'}) {
        Cell cell = to_cell(c);
        std::println("'{}' -> {} (номер {})", c, describe(cell), std::to_underlying(cell));
    }
}
