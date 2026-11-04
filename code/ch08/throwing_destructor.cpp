// Исключение из деструктора — программа аварийно завершается.
#include <print>
#include <stdexcept>

class Fragile {
public:
    ~Fragile() {
        throw std::runtime_error{"сломался при уборке"};   // так нельзя
    }
};

int main() {
    try {
        Fragile f;
        std::println("объект создан");
    } catch (const std::exception& e) {
        std::println("поймали: {}", e.what());   // не напечатается
    }
}

// build: expect-warning expect-abort
