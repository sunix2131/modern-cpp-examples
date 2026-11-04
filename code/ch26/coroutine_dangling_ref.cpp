// Ловушка: параметр-ссылка корутины на временный объект. Пока генератор спит,
// временная строка умирает — а он потом читает её.
#include <generator>
#include <print>
#include <string>

std::generator<char> letters(const std::string& word) {   // ссылка
    for (char c : word) {
        co_yield c;
    }
}

int main() {
    auto gen = letters(std::string{"goblin-"} + "patrol");   // временная строка умрёт на «;»
    for (char c : gen) {                                     // а тело корутины начнётся только здесь
        std::print("{}", c);
    }
    std::println();
}

// build: expect-sanitizer=address:stack-use-after-scope
