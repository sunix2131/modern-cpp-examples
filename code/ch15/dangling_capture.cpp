// Лямбда захватила по ссылке переменную, которая уже умерла.
#include <functional>
#include <print>

std::function<int()> make_counter() {
    int count = 0;
    return [&count]() { count = count + 1; return count; };   // так нельзя: count умрёт
}

int main() {
    auto next = make_counter();
    std::println("{}", next());
}

// build: expect-sanitizer=address:stack-use-after-return
