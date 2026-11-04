// std::stacktrace — «как я сюда попал»: цепочка вызовов на момент ошибки.
#include <print>
#include <stacktrace>

void open_chest(int key) {
    if (key != 42) {
        std::println("неверный ключ! Как мы сюда попали:\n{}", std::stacktrace::current());
    }
}

void explore_room() {
    open_chest(7);
}

int main() {
    explore_room();
}

// build: output-varies flags=-g link=-lstdc++exp
