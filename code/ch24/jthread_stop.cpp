// std::jthread сам делает join и умеет вежливо попросить остановиться.
#include <chrono>
#include <print>
#include <stop_token>
#include <thread>

using namespace std::chrono_literals;

int main() {
    std::jthread watchman{[](std::stop_token stop) {   // первый параметр — «флажок» остановки
        int rounds = 0;
        while (!stop.stop_requested()) {
            ++rounds;                                   // обходим подземелье
            std::this_thread::sleep_for(10ms);
        }
        std::println("сторож: меня попросили закончить, обходов больше нуля: {}", rounds > 0);
    }};

    std::this_thread::sleep_for(50ms);
    std::println("main: смена окончена");
    watchman.request_stop();                // поднять флажок
}   // ~jthread(): request_stop() и join() — сам
