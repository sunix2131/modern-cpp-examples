// «ноль» для любого типа — это T{}.
#include <print>
#include <string>
#include <vector>

template <typename T>
T total(const std::vector<T>& values) {
    T sum{};                              // int → 0, double → 0.0, string → ""
    for (const T& v : values) {
        sum = sum + v;
    }
    return sum;
}

int main() {
    std::println("{}", total(std::vector<int>{1, 2, 3}));
    std::println("{}", total(std::vector<double>{0.5, 0.25}));
    std::println("{}", total(std::vector<std::string>{"огне", "шар"}));
}
