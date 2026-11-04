// cout << a << b — это несколько вызовов: потоки вклиниваются между ними.
// Один вызов println выводит строку целиком.
#include <iostream>
#include <print>
#include <string>
#include <thread>
#include <vector>

int main() {
    auto cout_cook = [](int id) {
        for (int i = 0; i < 2000; ++i) {
            std::cout << "повар " << id << " нарезал " << i << '\n';
        }
    };
    auto println_cook = [](int id) {
        for (int i = 0; i < 2000; ++i) {
            std::println("повар {} нарезал {}", id, i);
        }
    };
    {
        std::vector<std::jthread> kitchen;
        for (int id = 1; id <= 3; ++id) {
            kitchen.emplace_back(cout_cook, id);
        }
    }
    std::cout.flush();
    {
        std::vector<std::jthread> kitchen;
        for (int id = 1; id <= 3; ++id) {
            kitchen.emplace_back(println_cook, id);
        }
    }
}

// build: output-varies
