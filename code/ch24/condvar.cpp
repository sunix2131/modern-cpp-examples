// condition_variable — колокольчик: повар спит, пока не принесут заказ.
#include <condition_variable>
#include <mutex>
#include <print>
#include <queue>
#include <string>
#include <thread>
#include <utility>

int main() {
    std::mutex m;
    std::condition_variable bell;
    std::queue<std::string> orders;         // защищено m
    bool closed = false;                    // защищено m

    std::jthread cook{[&] {
        int done = 0;
        while (true) {
            std::unique_lock lock{m};
            bell.wait(lock, [&] { return !orders.empty() || closed; });   // спит, отпустив ключ
            if (orders.empty()) {
                break;                      // закрылись, и заказов не осталось
            }
            std::string dish = std::move(orders.front());
            orders.pop();
            lock.unlock();                  // готовить можно и без ключа
            std::println("повар: готово «{}»", dish);
            ++done;
        }
        std::println("повар: смена окончена, блюд: {}", done);
    }};

    for (std::string dish : {"суп", "каша", "пирог"}) {
        {
            std::lock_guard lock{m};
            orders.push(dish);
        }
        bell.notify_one();                  // позвонить в колокольчик
    }
    {
        std::lock_guard lock{m};
        closed = true;
    }
    bell.notify_one();
}

// build: sanitize=thread
