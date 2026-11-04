// requires: несколько требований сразу — через && и ||.
#include <concepts>
#include <print>
#include <string>
#include <vector>

template <typename T>
    requires std::totally_ordered<T> && std::copyable<T>
T best_of(const std::vector<T>& values) {
    T best = values.front();
    for (const T& v : values) {
        if (best < v) {
            best = v;
        }
    }
    return best;
}

int main() {
    std::println("{}", best_of(std::vector{3, 9, 4}));
    std::println("{}", best_of(std::vector<std::string>{"лук", "меч", "щит"}));
}
