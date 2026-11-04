// mutable: лямбде разрешено менять свою копию.
#include <print>

int main() {
    auto next_id = [id = 0]() mutable { id = id + 1; return id; };   // id живёт внутри лямбды
    int first = next_id();
    int second = next_id();
    int third = next_id();
    std::println("{} {} {}", first, second, third);
}
