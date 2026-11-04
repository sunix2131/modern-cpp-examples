// CTAD (C++17): тип шаблона класса выводится из аргументов конструктора.
#include <array>
#include <print>
#include <string>
#include <utility>
#include <vector>

template <typename T>
struct Box {
    T content;
};

int main() {
    std::vector numbers{1, 2, 3};                 // std::vector<int>
    std::pair hit{"гоблин", 3};                   // std::pair<const char*, int>
    std::array slots{1.5, 2.5};                   // std::array<double, 2>
    Box gift{std::string{"меч"}};                 // Box<std::string> — агрегат, тоже выводится

    std::println("{} {} {} {}", numbers.size(), hit.second, slots.size(), gift.content);
}
