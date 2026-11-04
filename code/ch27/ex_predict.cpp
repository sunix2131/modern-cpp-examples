// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <flat_map>
#include <mdspan>
#include <print>
#include <vector>

int main() {
    std::vector<int> v{1, 2, 3, 4, 5, 6};
    std::mdspan<int, std::dextents<int, 2>> a{v.data(), 2, 3};
    std::mdspan<int, std::dextents<int, 2>> b{v.data(), 3, 2};
    std::println("{} {}", a[1, 0], b[1, 0]);
    a[0, 2] = 30;
    std::println("{} {}", b[1, 0], v[2]);

    std::flat_map<int, char> m{{3, 'c'}, {1, 'a'}, {2, 'b'}, {1, 'a'}};
    std::println("{} {}", m.size(), m.keys());
    m[4] = 'd';
    std::println("{} {}", m.size(), m.values());
}
