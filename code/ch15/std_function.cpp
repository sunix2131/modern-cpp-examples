// std::function — коробка для чего угодно, что можно вызвать.
#include <functional>
#include <map>
#include <print>
#include <string>

int heal(int hp) { return hp + 5; }

int main() {
    int bonus = 3;
    std::map<std::string, std::function<int(int)>> spells{
        {"исцеление", heal},                                      // обычная функция
        {"огонь", [](int hp) { return hp - 7; }},                 // лямбда
        {"благословение", [bonus](int hp) { return hp + bonus; }} // лямбда с захватом
    };
    int hp = 10;
    for (const auto& [name, cast] : spells) {
        hp = cast(hp);
        std::println("{:<14} → {}", name, hp);
    }

    std::function<int(int)> empty;
    std::println("пустая коробка? {}", !empty);
    try {
        empty(1);
    } catch (const std::bad_function_call&) {
        std::println("вызов пустой std::function: bad_function_call");
    }
}
