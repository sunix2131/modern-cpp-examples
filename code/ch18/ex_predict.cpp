// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <print>
#include <stdexcept>
#include <string>

struct Torch {
    std::string name;
    explicit Torch(const std::string& n) : name{n} { std::print("+{} ", name); }
    ~Torch() { std::print("-{} ", name); }
};

int level2(int x) {
    Torch t{"b"};
    if (x > 1) {
        throw std::out_of_range{"далеко"};
    }
    return x * 10;
}

int level1(int x) {
    Torch t{"a"};
    try {
        return level2(x);
    } catch (const std::invalid_argument&) {
        std::print("[invalid] ");
        return -1;
    }
}

int main() {
    for (int x : {1, 2}) {
        try {
            std::print("{} ", level1(x));
        } catch (const std::logic_error& e) {
            std::print("[logic: {}] ", e.what());
        }
        std::println("|");
    }
}
