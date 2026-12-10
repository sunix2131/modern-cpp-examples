// Итератор на временный контейнер — ranges::dangling.
#include <algorithm>
#include <vector>

std::vector<int> make_loot() {
    return {5, 40, 15};
}

int main() {
    auto it = std::ranges::max_element(make_loot());   // контейнер умрет в конце строки
    return *it;                                          // так нельзя: it — dangling
}

// build: expect-error
