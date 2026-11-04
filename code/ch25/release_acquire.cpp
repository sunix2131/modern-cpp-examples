// «Сначала положи посылку, потом подними флажок»: release и acquire.
#include <atomic>
#include <print>
#include <string>
#include <thread>

int main() {
    std::string parcel;                     // обычные данные, не атомик
    std::atomic<bool> ready{false};         // флажок «посылка готова»

    std::jthread postman{[&] {
        parcel = "карта третьего уровня";                // 1. положил посылку
        ready.store(true, std::memory_order_release);    // 2. поднял флажок
    }};

    while (!ready.load(std::memory_order_acquire)) {     // 3. увидел флажок...
        std::this_thread::yield();
    }
    std::println("получено: {}", parcel);                // 4. ...значит, видит и посылку
}

// build: sanitize=thread
