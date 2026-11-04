// view пережил контейнер, на который смотрел.
#include <print>
#include <ranges>
#include <vector>

int main() {
    auto evens = [] {
        std::vector<int> local{1, 2, 3, 4};
        return local | std::views::filter([](int x) { return x % 2 == 0; });   // окно в local
    };
    for (int x : evens()) {               // local уже уничтожен
        std::print("{} ", x);
    }
    std::println();
}

// build: expect-sanitizer=address:stack-use-after-return
