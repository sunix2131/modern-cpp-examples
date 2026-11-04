// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <algorithm>
#include <print>
#include <vector>

int main() {
    std::vector<int> v{5, 3, 8, 1, 9, 2};
    int limit = 4;
    int calls = 0;

    auto big = [limit, &calls](int x) {
        calls = calls + 1;
        return x > limit;
    };
    limit = 100;

    std::println("{}", std::count_if(v.begin(), v.end(), big));
    std::println("{}", calls);

    auto it = std::find_if(v.begin(), v.end(), big);
    std::println("{} {}", *it, calls);

    std::sort(v.begin(), v.end(), [](int a, int b) { return a > b; });
    std::println("{} {}", v.front(), v.back());
}
