// Какие атомики «настоящие», а какие внутри прячут замок — зависит от платформы.
#include <atomic>
#include <memory>
#include <print>

struct Stats {
    int hp;
    int gold;
};

struct Big {
    long long a, b, c;
};

int main() {
    std::println("atomic<bool>:       {}", std::atomic<bool>::is_always_lock_free);
    std::println("atomic<int>:        {}", std::atomic<int>::is_always_lock_free);
    std::println("atomic<long long>:  {}", std::atomic<long long>::is_always_lock_free);
    std::println("atomic<Stats>:      {}", std::atomic<Stats>::is_always_lock_free);
    std::println("atomic<Big>:        {}", std::atomic<Big>::is_always_lock_free);
    std::atomic<Big> big{Big{1, 2, 3}};
    std::println("atomic<Big> сейчас: {}", big.is_lock_free());
    std::println("atomic<shared_ptr>: {}", std::atomic<std::shared_ptr<int>>::is_always_lock_free);
}

// build: output-varies link=-latomic
