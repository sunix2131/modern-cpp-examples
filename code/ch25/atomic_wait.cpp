// atomic::wait/notify (C++20): уснуть, пока значение не изменится.
#include <atomic>
#include <print>
#include <thread>

int main() {
    std::atomic<int> gate{0};               // 0 — ворота закрыты

    std::jthread guard{[&gate] {
        gate.wait(0);                       // спит, пока gate == 0 (без кручения в цикле)
        std::println("стражник: ворота открыты, значение {}", gate.load());
    }};

    std::println("main: открываю ворота");
    gate.store(1);
    gate.notify_one();                      // разбудить того, кто ждет
}

// build: sanitize=thread
