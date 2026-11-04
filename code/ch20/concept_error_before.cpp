// До концептов: ошибка всплывает глубоко внутри стандартной библиотеки.
#include <algorithm>
#include <print>
#include <string>
#include <vector>

struct Monster {
    std::string name;
    int hp = 0;
};

template <typename T>
void show_sorted(std::vector<T> things) {
    std::sort(things.begin(), things.end());
    std::println("отсортировано: {}", things.size());
}

int main() {
    show_sorted(std::vector<Monster>{{"гоблин", 5}, {"крыса", 2}});   // монстров не сравнить
}

// build: expect-error
