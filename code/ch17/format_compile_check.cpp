// Формат проверяется при компиляции.
#include <print>

int main() {
    std::println("герой {} нашел {} золота", "Ирма");   // два поля, один аргумент
}

// build: expect-error
