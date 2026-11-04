// Формат проверяется при компиляции.
#include <print>

int main() {
    std::println("герой {} нашёл {} золота", "Ирма");   // два поля, один аргумент
}

// build: expect-error
