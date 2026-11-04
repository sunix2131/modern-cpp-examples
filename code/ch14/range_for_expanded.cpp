// Что на самом деле делает цикл for (x : контейнер).
#include <print>
#include <vector>

int main() {
    std::vector<int> gold{5, 10, 20};

    for (int g : gold) {                        // так пишем мы
        std::print("{} ", g);
    }
    std::println();

    {                                           // так его разворачивает компилятор
        auto&& range = gold;
        auto first = range.begin();
        auto last = range.end();
        for (; first != last; ++first) {
            int g = *first;
            std::print("{} ", g);
        }
    }
    std::println();
}
