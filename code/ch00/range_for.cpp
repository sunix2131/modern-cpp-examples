// Как мы пишем цикл по списку — и как его видит компилятор.
#include <print>
#include <vector>

int main() {
    std::vector<int> coins{5, 10, 25};

    // Так пишем мы:
    for (int c : coins) {
        std::print("{} ", c);
    }
    std::println();

    // Примерно так его разворачивает компилятор (это и показывает C++ Insights):
    {
        auto&& range = coins;
        auto begin = range.begin();
        auto end = range.end();
        for (; begin != end; ++begin) {
            int c = *begin;
            std::print("{} ", c);
        }
    }
    std::println();
}
