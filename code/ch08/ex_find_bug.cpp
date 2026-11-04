// Где утечка и как избавиться от неё навсегда?
#include <print>
#include <stdexcept>

int average_damage(int count) {
    int* hits = new int[count];
    for (int i = 0; i < count; ++i) {
        hits[i] = (i + 1) * 2;
    }
    if (count > 3) {
        throw std::runtime_error{"слишком много ударов"};
    }
    int sum = 0;
    for (int i = 0; i < count; ++i) {
        sum = sum + hits[i];
    }
    delete[] hits;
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

// build: expect-sanitizer=address:detected_memory_leaks
