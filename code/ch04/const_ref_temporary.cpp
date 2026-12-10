// const& может привязаться к временному значению и продлить ему жизнь.
#include <print>

int roll() { return 6; }

int main() {
    const int& lucky = roll();       // временное 6 живет, пока жива ссылка
    const int& seven = 3 + 4;        // и это тоже временное значение
    std::println("{} {}", lucky, seven);
    // int& oops = roll();           // а обычная ссылка — нельзя: ошибка компиляции
}
