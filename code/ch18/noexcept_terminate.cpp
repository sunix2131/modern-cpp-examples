// Исключение вылетает из noexcept-функции — немедленный terminate.
#include <print>
#include <stdexcept>

void risky() {
    throw std::runtime_error{"неожиданно"};
}

void promise_never_throws() noexcept {
    risky();                                     // обещание нарушено
}

int main() {
    try {
        promise_never_throws();
    } catch (const std::exception& e) {
        std::println("поймали: {}", e.what());   // не сработает
    }
}

// build: expect-abort
