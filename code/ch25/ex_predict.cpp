// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <atomic>
#include <print>

int main() {
    std::atomic<int> a{3};
    std::println("{}", a++);
    std::println("{}", ++a);
    std::println("{}", a.fetch_sub(2));
    std::println("{}", a.exchange(10));

    int e = 4;
    bool ok = a.compare_exchange_strong(e, 0);
    std::println("{} {} {}", ok, e, a.load());
}
