// std::async — «посчитай в фоне», future — квитанция, по которой забирают результат.
#include <future>
#include <numeric>
#include <print>
#include <vector>

long long count_gold(const std::vector<int>& chests) {
    return std::accumulate(chests.begin(), chests.end(), 0LL);
}

int main() {
    std::vector<int> east(1000, 3);
    std::vector<int> west(2000, 5);

    std::future<long long> f = std::async(std::launch::async, count_gold, std::cref(east));
    long long w = count_gold(west);         // а мы пока считаем своё
    long long e = f.get();                  // ждём квитанцию (если ещё не готово)

    std::println("восток {}, запад {}, всего {}", e, w, e + w);
}
