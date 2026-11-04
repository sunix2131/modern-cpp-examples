// Сумма по частям в нескольких потоках.
#include <algorithm>
#include <cstddef>
#include <future>
#include <numeric>
#include <print>
#include <span>
#include <vector>

long long parallel_sum(std::span<const int> data, int parts) {
    std::vector<std::future<long long>> pieces;
    std::size_t chunk = (data.size() + static_cast<std::size_t>(parts) - 1) / static_cast<std::size_t>(parts);
    for (std::size_t begin = 0; begin < data.size(); begin += chunk) {
        std::span<const int> piece = data.subspan(begin, std::min(chunk, data.size() - begin));
        pieces.push_back(std::async(std::launch::async, [piece] {   // span — копия окна, не данных
            return std::accumulate(piece.begin(), piece.end(), 0LL);
        }));
    }
    long long total = 0;
    for (auto& f : pieces) {
        total += f.get();
    }
    return total;
}

int main() {
    std::vector<int> coins(1'000'001);
    std::iota(coins.begin(), coins.end(), 0);           // 0, 1, 2, …, 1000000
    std::println("{}", parallel_sum(coins, 4));
    std::println("{}", parallel_sum(coins, 7));
    std::println("{}", parallel_sum(std::vector<int>{}, 3));
}

// build: sanitize=thread
