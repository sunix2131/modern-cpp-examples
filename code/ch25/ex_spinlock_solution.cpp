// Самодельный спинлок на atomic_flag.
// Учебный пример! В настоящем коде бери std::mutex (CP.100).
#include <atomic>
#include <mutex>
#include <print>
#include <thread>

class SpinLock {
public:
    void lock() {
        while (flag_.test_and_set(std::memory_order_acquire)) {   // занято — ждем
            flag_.wait(true, std::memory_order_relaxed);          // C++20: спать, а не крутиться
        }
    }
    void unlock() {
        flag_.clear(std::memory_order_release);
        flag_.notify_one();
    }

private:
    std::atomic_flag flag_;                 // C++20: по умолчанию «опущен»
};

int main() {
    SpinLock spin;
    int gold = 0;                           // защищено spin
    auto collect = [&] {
        for (int i = 0; i < 100'000; ++i) {
            std::lock_guard lock{spin};     // есть lock() и unlock() — подходит lock_guard
            ++gold;
        }
    };
    {
        std::jthread a{collect};
        std::jthread b{collect};
    }
    std::println("золото: {}", gold);
}

// build: sanitize=thread
