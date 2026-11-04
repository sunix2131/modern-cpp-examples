// Прогулка по <algorithm>: готовые инструменты вместо самодельных циклов.
#include <algorithm>
#include <numeric>
#include <print>
#include <vector>

bool is_heavy(int damage) { return damage >= 10; }
int doubled(int x) { return x * 2; }

int main() {
    std::vector<int> hits{4, 12, 7, 15, 3, 9};

    std::println("есть 7? {}", std::find(hits.begin(), hits.end(), 7) != hits.end());
    auto heavy = std::find_if(hits.begin(), hits.end(), is_heavy);
    std::println("первый тяжёлый удар: {}", *heavy);
    std::println("тяжёлых ударов: {}", std::count_if(hits.begin(), hits.end(), is_heavy));
    std::println("все больше нуля? {}", std::all_of(hits.begin(), hits.end(), [](int h) { return h > 0; }));
    std::println("самый слабый: {}", *std::min_element(hits.begin(), hits.end()));
    std::println("сумма: {}", std::accumulate(hits.begin(), hits.end(), 0));

    std::vector<int> crits(hits.size());
    std::transform(hits.begin(), hits.end(), crits.begin(), doubled);   // каждый ×2
    std::sort(hits.begin(), hits.end());
    std::print("по возрастанию:");
    for (int h : hits) {
        std::print(" {}", h);
    }
    std::println();
    std::println("криты: {} {} …", crits[0], crits[1]);
}
