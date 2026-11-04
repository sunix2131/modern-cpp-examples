// Замер «на коленке»: поиск в map, flat_map и неотсортированном vector.
#include <algorithm>
#include <chrono>
#include <flat_map>
#include <map>
#include <print>
#include <random>
#include <utility>
#include <vector>

template <typename F>
double measure_ms(F&& work) {
    auto start = std::chrono::steady_clock::now();
    std::forward<F>(work)();
    std::chrono::duration<double, std::milli> elapsed = std::chrono::steady_clock::now() - start;
    return elapsed.count();
}

int main() {
    constexpr int items = 1000, rounds = 2000;
    std::map<int, int> tree;
    std::flat_map<int, int> flat;
    std::vector<std::pair<int, int>> plain;
    std::mt19937 gen{42};
    std::vector<int> keys;
    for (int i = 0; i < items; ++i) {
        int key = static_cast<int>(gen() % 100'000);
        tree[key] = i;
        flat[key] = i;
        plain.emplace_back(key, i);
        keys.push_back(key);
    }

    long long sum = 0;                      // результат используем — иначе оптимизатор выбросит работу
    double t_tree = measure_ms([&] {
        for (int r = 0; r < rounds; ++r)
            for (int k : keys) sum += tree.find(k)->second;
    });
    double t_flat = measure_ms([&] {
        for (int r = 0; r < rounds; ++r)
            for (int k : keys) sum += flat.find(k)->second;
    });
    double t_plain = measure_ms([&] {
        for (int r = 0; r < rounds / 100; ++r)  // в 100 раз меньше кругов — иначе ждать долго
            for (int k : keys) sum += std::ranges::find(plain, k, &std::pair<int, int>::first)->second;
    });
    std::println("map:      {:7.1f} мс", t_tree);
    std::println("flat_map: {:7.1f} мс", t_flat);
    std::println("vector:   {:7.1f} мс (×100 = {:.0f} мс)", t_plain, t_plain * 100);
    std::println("контрольная сумма: {}", sum);
}

// build: output-varies flags=-O2
