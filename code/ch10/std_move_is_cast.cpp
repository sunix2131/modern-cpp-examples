// std::move ничего не перемещает: это лишь разрешение «можно забрать».
#include <print>
#include <string>
#include <utility>

int main() {
    std::string scroll = "свиток огня";

    std::string&& permit = std::move(scroll);       // только «пометили», ничего не забрали
    std::println("после std::move: '{}'", scroll);

    std::string taker = std::move(scroll);          // а вот здесь забрал конструктор перемещения
    std::println("после перемещения: '{}' и '{}'", scroll, taker);
    std::println("размер permit: {}", permit.size());   // permit — та же переменная scroll
}
