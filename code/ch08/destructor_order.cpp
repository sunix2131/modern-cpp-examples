// Объекты уничтожаются в порядке, обратном созданию.
#include <print>
#include <string>

class Noisy {
public:
    explicit Noisy(const std::string& name) : name_{name} { std::println("+ {}", name_); }
    ~Noisy() { std::println("- {}", name_); }
private:
    std::string name_;
};

int main() {
    Noisy a{"фундамент"};
    Noisy b{"стены"};
    Noisy c{"крыша"};
    std::println("дом построен");
}   // разбираем: крыша, стены, фундамент
