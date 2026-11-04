// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <print>
#include <string>

class Noisy {
public:
    explicit Noisy(const std::string& name) : name_{name} { std::print("+{} ", name_); }
    ~Noisy() { std::print("-{} ", name_); }
private:
    std::string name_;
};

void visit() {
    Noisy guard{"g"};
    for (int i = 0; i < 2; ++i) {
        Noisy step{"s"};
    }
}

int main() {
    Noisy a{"a"};
    {
        Noisy b{"b"};
        visit();
        Noisy c{"c"};
    }
    Noisy d{"d"};
    std::println("| конец main");
}
