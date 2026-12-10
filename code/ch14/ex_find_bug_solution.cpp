// Один контейнер — одна пара итераторов.
#include <print>
#include <string>
#include <vector>

std::vector<std::string> make_bag() {
    return {"меч", "щит", "лук"};
}

int main() {
    std::vector<std::string> bag = make_bag();     // контейнер живет, пока мы по нему идем
    for (auto it = bag.begin(); it != bag.end(); ++it) {
        std::println("{}", *it);
    }
    for (const std::string& item : make_bag()) {   // range-for сам продлевает жизнь временного
        std::print("{} ", item);
    }
    std::println();
}
