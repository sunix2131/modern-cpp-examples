// «Подземелье», глава 27: реализация карты.
#include "level.h"

namespace dungeon {

bool Level::is_inside(Position p) const {
    return p.y >= 0 && p.y < height() && p.x >= 0 && p.x < width(p.y);
}

int Level::width(int y) const {
    if (y < 0 || y >= height()) {
        return 0;
    }
    return static_cast<int>(rows_[y].size());
}

int Level::max_width() const {
    int widest = 0;
    for (int y = 0; y < height(); ++y) {
        widest = width(y) > widest ? width(y) : widest;
    }
    return widest;
}

char Level::symbol(Position p) const {
    return is_inside(p) ? rows_[p.y][p.x] : '#';
}

Cell Level::cell(Position p) const {
    switch (symbol(p)) {
        case '#': return Cell::Wall;
        case '$': return Cell::Chest;
        case '>': return Cell::Exit;
        default:  return Cell::Floor;
    }
}

}  // namespace dungeon
