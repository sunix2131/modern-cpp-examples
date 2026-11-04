// Семантика значений: копия живёт своей жизнью.
#include <print>
#include <string>

struct Sword {
    std::string name;
    int bonus = 0;
};

int main() {
    int a = 10;
    int b = a;            // копия числа
    b = b + 5;
    std::println("int: a = {}, b = {}", a, b);

    Sword first{"Меч", 1};
    Sword second = first;           // копия объекта: и имя, и бонус
    second.bonus = 2;
    second.name = second.name + " (заточен)";
    std::println("first:  {} +{}", first.name, first.bonus);
    std::println("second: {} +{}", second.name, second.bonus);

    Sword* note = &first;           // а это не копия, а записка с адресом
    note->bonus = 5;
    std::println("через указатель: first +{}", first.bonus);
}
