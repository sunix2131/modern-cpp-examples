// Ловушка: std::thread уничтожается, а его не дождались и не отпустили.
#include <print>
#include <thread>

int main() {
    std::thread helper{[] { std::println("помощник: начинаю"); }};
    std::println("main: ухожу");
}   // ~thread() видит «живой» поток без join -> std::terminate

// build: expect-abort
