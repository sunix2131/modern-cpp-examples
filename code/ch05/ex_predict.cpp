// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <print>

int counter = 100;

int next_id() {
    static int id = 0;
    id = id + 1;
    return id;
}

int bump() {
    int counter = 0;        // локальная — заслоняет глобальную с тем же именем
    counter = counter + 1;
    return counter;
}

int main() {
    std::print("{} ", next_id());
    std::print("{} ", next_id());
    std::print("{} ", bump());
    std::print("{} ", bump());
    std::println("{}", counter);
}
