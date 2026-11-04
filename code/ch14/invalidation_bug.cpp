// Итератор пережил переезд вектора.
#include <print>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> bag{"меч"};
    auto sword = bag.begin();          // закладка на меч
    bag.push_back("щит");              // вектор переехал — закладка в старом буфере
    std::println("{}", *sword);
}

// build: expect-sanitizer=address:heap-use-after-free
