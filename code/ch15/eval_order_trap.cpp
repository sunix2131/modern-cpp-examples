// Порядок вычисления аргументов функции не задан.
#include <print>

int main() {
    auto next_id = [id = 0]() mutable { id = id + 1; return id; };
    std::println("{} {} {}", next_id(), next_id(), next_id());   // 1 2 3? или 3 2 1?
}

// build: output-varies
