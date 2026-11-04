// Компаратор с <= нарушает строгий порядок — sort выходит за границы.
#include <algorithm>
#include <print>
#include <vector>

int main() {
    std::vector<int> prices(100, 5);                        // сто одинаковых цен
    std::sort(prices.begin(), prices.end(),
              [](int a, int b) { return a <= b; });          // так нельзя: <= вместо <
    std::println("отсортировано: {}", prices.size());
}

// build: expect-sanitizer=address:heap-buffer-overflow
