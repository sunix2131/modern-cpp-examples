// Деструктор вызывается сам, когда объект умирает.
#include <print>
#include <string>

class Torch {
public:
    explicit Torch(const std::string& where) : where_{where} {
        std::println("  факел зажжен: {}", where_);
    }
    ~Torch() {                                        // деструктор: ~ и имя класса
        std::println("  факел погашен: {}", where_);
    }
private:
    std::string where_;
};

int main() {
    std::println("входим в коридор");
    {
        Torch corridor{"коридор"};
        std::println("  идем по коридору");
    }                                                 // corridor умирает здесь
    std::println("вышли из коридора");
}
