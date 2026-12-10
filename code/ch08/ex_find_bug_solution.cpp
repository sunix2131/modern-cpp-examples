// std::vector убирает память сам.
#include <print>
#include <stdexcept>
#include <vector>

int average_damage(int count) {
    std::vector<int> hits(count);          // владеет памятью: деструктор ее освободит
    for (int i = 0; i < count; ++i) {
        hits[i] = (i + 1) * 2;
    }
    if (count > 3) {
        throw std::runtime_error{"слишком много ударов"};   // утечки нет
    }
    int sum = 0;
    for (int h : hits) {
        sum = sum + h;
    }
    return sum / count;
}

int main() {
    std::println("{}", average_damage(3));
    try {
        std::println("{}", average_damage(5));
    } catch (const std::exception& e) {
        std::println("ошибка: {}", e.what());
    }
}
