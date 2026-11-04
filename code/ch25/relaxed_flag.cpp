// Ловушка: relaxed для флажка готовности. Флажок виден, а посылка — не обязательно.
#include <atomic>
#include <print>
#include <string>
#include <thread>

int main() {
    std::string parcel;
    std::atomic<bool> ready{false};

    std::jthread postman{[&] {
        parcel = "карта третьего уровня";
        ready.store(true, std::memory_order_relaxed);    // никаких обещаний о parcel
    }};

    while (!ready.load(std::memory_order_relaxed)) {
        std::this_thread::yield();
    }
    std::println("получено: {}", parcel);                // гонка: parcel не синхронизирован
}

// build: expect-sanitizer=thread:data_race
