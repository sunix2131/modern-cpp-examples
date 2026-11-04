// С концептом: ошибка — прямо в месте вызова, с причиной.
#include <algorithm>
#include <concepts>
#include <print>
#include <string>
#include <vector>

struct Monster {
    std::string name;
    int hp = 0;
};

template <std::totally_ordered T>
void show_sorted(std::vector<T> things) {
    std::sort(things.begin(), things.end());
    std::println("отсортировано: {}", things.size());
}

int main() {
    show_sorted(std::vector<Monster>{{"гоблин", 5}, {"крыса", 2}});   // монстров не сравнить
}

// build: expect-error
