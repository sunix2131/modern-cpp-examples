// reserve: место заранее — ни одного переезда.
#include <print>
#include <vector>

int count_moves(bool use_reserve) {
    std::vector<int> v;
    if (use_reserve) {
        v.reserve(1000);
    }
    int moves = 0;
    const int* old_data = v.data();
    for (int i = 0; i < 1000; ++i) {
        v.push_back(i);
        if (v.data() != old_data) {
            moves = moves + 1;
            old_data = v.data();
        }
    }
    return moves;
}

int main() {
    std::println("без reserve: переездов {}", count_moves(false));
    std::println("с reserve:   переездов {}", count_moves(true));
}
