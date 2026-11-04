// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <functional>
#include <future>
#include <latch>
#include <print>
#include <thread>

void twice(int& x) {
    x *= 2;
}

int main() {
    int a = 5;
    {
        std::jthread t1{twice, std::ref(a)};
    }
    {
        std::jthread t2{[a]() mutable { a += 100; }};
    }
    std::println("{}", a);

    std::future<int> f = std::async(std::launch::async, [](int x) { return x * 3; }, a);
    a = 1;
    std::println("{} {}", f.get(), a);

    int parts[2]{};
    std::latch done{2};
    std::jthread x{[&] { parts[0] = 4; done.count_down(); }};
    std::jthread y{[&] { parts[1] = 6; done.count_down(); }};
    done.wait();
    std::println("{}", parts[0] + parts[1]);
}

// build: sanitize=thread
