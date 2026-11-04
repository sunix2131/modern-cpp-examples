// Цена копии: скопировать сундук или переложить его целиком.
#include <chrono>
#include <print>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::vector<std::string> chest;
    for (int i = 0; i < 200'000; ++i) {
        chest.push_back("предмет с длинным-предлинным названием №" + std::to_string(i));
    }

    auto t0 = std::chrono::steady_clock::now();
    std::vector<std::string> copy = chest;                 // копия: 200 000 строк заново
    auto t1 = std::chrono::steady_clock::now();
    std::vector<std::string> moved = std::move(chest);     // перемещение: три указателя
    auto t2 = std::chrono::steady_clock::now();

    using us = std::chrono::microseconds;
    std::println("копия:       {} мкс", std::chrono::duration_cast<us>(t1 - t0).count());
    std::println("перемещение: {} мкс", std::chrono::duration_cast<us>(t2 - t1).count());
    std::println("в копии {}, в перемещённом {}, в старом {}", copy.size(), moved.size(), chest.size());
}

// build: output-varies
