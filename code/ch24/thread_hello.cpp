// Два повара работают одновременно: порядок строк каждый раз свой.
#include <print>
#include <string>
#include <thread>

void cook(const std::string& name, int dishes) {
    for (int i = 1; i <= dishes; ++i) {
        std::println("{}: блюдо {}", name, i);
    }
}

int main() {
    std::thread arya{cook, "Арья", 3};      // поток стартует сразу при создании
    std::thread boris{cook, "Борис", 3};
    std::println("main: повара работают");
    arya.join();                            // дождаться, пока Арья закончит
    boris.join();
    std::println("main: всё готово");
}

// build: output-varies
