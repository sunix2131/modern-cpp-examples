// Итератор — палец на элементе: *, ++, сравнение с end().
#include <print>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> bag{"меч", "зелье", "карта"};

    std::vector<std::string>::iterator it = bag.begin();   // палец на первом
    std::println("первый: {}", *it);                         // * — что под пальцем
    ++it;                                                    // ++ — на следующий
    std::println("второй: {} ({} байт)", *it, it->size());   // -> — член элемента
    *it = "эликсир";                                         // через итератор можно менять

    for (auto p = bag.begin(); p != bag.end(); ++p) {        // обход «вручную»
        std::print("[{}] ", *p);
    }
    std::println();
}
