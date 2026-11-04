// В каком порядке умирают поля.
#include <print>
#include <string>

class Noisy {
public:
    explicit Noisy(const std::string& name) : name_{name} { std::println("+ {}", name_); }
    ~Noisy() { std::println("- {}", name_); }
private:
    std::string name_;
};

class Party {
public:
    Party() : warrior_{"воин"}, mage_{"маг"} { std::println("отряд собран"); }
    ~Party() { std::println("отряд расходится"); }
private:
    Noisy warrior_;     // объявлен первым — создаётся первым
    Noisy mage_;
};

int main() {
    Party party;
    Noisy torch{"факел"};
}
