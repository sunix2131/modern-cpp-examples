// Читать общее тоже нужно под замком.
#include <mutex>
#include <print>
#include <thread>

class Treasury {
public:
    void deposit(int amount) {
        std::lock_guard lock{m_};
        gold_ += amount;
    }
    int gold() const {
        std::lock_guard lock{m_};           // mutable: замок можно взять и в const-методе
        return gold_;
    }

private:
    mutable std::mutex m_;
    int gold_ = 0;
};

int main() {
    Treasury treasury;
    {
        std::jthread miner{[&] {
            for (int i = 0; i < 100'000; ++i) {
                treasury.deposit(1);
            }
        }};
        std::jthread auditor{[&] {
            int last = 0;
            bool ok = true;
            for (int i = 0; i < 10'000; ++i) {
                int now = treasury.gold();
                ok = ok && now >= last;     // золото не должно убывать
                last = now;
            }
            std::println("ревизор: {}", ok ? "всё сходится" : "недостача!");
        }};
    }
    std::println("в казне: {}", treasury.gold());
}

// build: sanitize=thread
