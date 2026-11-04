// Раскрутка стека: исключение летит, деструкторы всех кадров срабатывают.
#include <print>
#include <stdexcept>
#include <string>

struct Guard {
    std::string name;
    explicit Guard(const std::string& n) : name{n} { std::println("  вход: {}", name); }
    ~Guard() { std::println("  выход: {}", name); }
};

void open_door() {
    Guard g{"open_door"};
    throw std::runtime_error{"дверь заклинило"};
}

void explore() {
    Guard g{"explore"};
    open_door();
    std::println("  сюда не дойдём");
}

int main() {
    Guard g{"main"};
    try {
        explore();
    } catch (const std::exception& e) {
        std::println("  поймали в main: {}", e.what());
    }
    std::println("  игра продолжается");
}
