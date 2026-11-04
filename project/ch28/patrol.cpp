// «Подземелье», глава 28: маршруты патрулей — корутины, которые выдают шаги.
#include "patrol.h"

namespace dungeon {

Route back_and_forth(Offset dir, int steps) {   // параметры — по значению (раздел 26.4)
    const Offset back{-dir.dx, -dir.dy};
    while (true) {
        for (int i = 0; i < steps; ++i) {
            co_yield dir;
        }
        for (int i = 0; i < steps; ++i) {
            co_yield back;
        }
    }
}

}  // namespace dungeon
