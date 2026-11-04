// char — это маленькое число с «наклейкой» символа.
#include <print>

int main() {
    char letter = 'A';
    std::println("символ: {}", letter);
    std::println("его номер: {}", static_cast<int>(letter));
    std::println("'A' + 1 = {}", letter + 1);                    // char + int → int
    std::println("следующая буква: {}", static_cast<char>(letter + 1));
}
