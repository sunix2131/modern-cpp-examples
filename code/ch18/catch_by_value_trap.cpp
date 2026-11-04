// Ловить по значению — срезать исключение.
#include <print>
#include <stdexcept>

int main() {
    try {
        throw std::runtime_error{"сундук заперт"};
    } catch (std::exception e) {                 // так нельзя: копия базы, текст потерян
        std::println("поймали: {}", e.what());
    }
}

// build: expect-warning gcc-only
