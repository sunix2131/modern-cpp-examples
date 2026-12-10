// RAII-таймер: замер начинается в конструкторе и кончается в деструкторе.
#include <chrono>
#include <print>
#include <string>

class ScopedTimer {
public:
    explicit ScopedTimer(const std::string& label)
        : label_{label}, start_{std::chrono::steady_clock::now()} {}

    ~ScopedTimer() {
        auto elapsed = std::chrono::steady_clock::now() - start_;
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(elapsed);
        std::println("{}: {} мкс", label_, us.count());
    }

private:
    std::string label_;
    std::chrono::steady_clock::time_point start_;
};

long long sum_to(int n) {
    ScopedTimer timer{"sum_to"};      // вся функция под замером — одна строка
    long long total = 0;
    for (int i = 1; i <= n; ++i) {
        total = total + i;
        if (total > 1'000'000'000'000) {
            return -1;                // ранний выход — таймер все равно отчитается
        }
    }
    return total;
}

int main() {
    std::println("{}", sum_to(1'000'000));
}

// build: output-varies
