// std::atomic<int> — турникет: щелкает строго по одному, без мьютекса.
#include <atomic>
#include <print>
#include <thread>

int main() {
    std::atomic<int> gold{0};
    auto collect = [&gold] {
        for (int i = 0; i < 1'000'000; ++i) {
            ++gold;                         // одно неделимое «прочитать-прибавить-записать»
        }
    };
    {
        std::jthread a{collect};
        std::jthread b{collect};
    }
    std::println("золото: {}", gold.load());
}

// build: sanitize=thread
