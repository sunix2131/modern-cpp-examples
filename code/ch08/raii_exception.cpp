// Даже при исключении деструкторы срабатывают — стек «разматывается».
#include <print>
#include <stdexcept>
#include <string>

class Torch {
public:
    explicit Torch(const std::string& where) : where_{where} { std::println("  зажжён: {}", where_); }
    ~Torch() { std::println("  погашен: {}", where_); }
private:
    std::string where_;
};

void enter_cave() {
    Torch torch{"пещера"};
    std::println("  в пещере обвал!");
    throw std::runtime_error{"обвал"};    // аварийный выход из функции
    std::println("  сюда не дойдём");
}

int main() {
    try {
        enter_cave();
    } catch (const std::exception& e) {
        std::println("поймали: {}", e.what());
    }
}
