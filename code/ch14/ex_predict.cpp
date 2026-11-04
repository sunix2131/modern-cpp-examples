// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <print>
#include <vector>

int main() {
    std::vector<int> v{1, 2, 3, 4, 5, 6, 7};
    auto first = v.begin() + 1;
    auto last = v.end() - 2;
    std::println("{} {} {}", *first, *(last - 1), last - first);

    auto r = v.rbegin();
    ++r;
    std::println("{}", *r);

    auto it = v.erase(v.begin() + 2);
    std::println("{} {}", *it, v.size());

    int sum = 0;
    for (auto p = v.begin(); p != v.end(); p += 2) {
        sum = sum + *p;
    }
    std::println("{}", sum);
}
