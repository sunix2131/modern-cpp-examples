// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <memory>
#include <print>
#include <string>
#include <utility>

struct Rune {
    std::string name;
    explicit Rune(const std::string& n) : name{n} { std::print("+{} ", name); }
    ~Rune() { std::print("-{} ", name); }
};

int main() {
    auto a = std::make_unique<Rune>("a");
    auto b = std::make_shared<Rune>("b");
    {
        auto c = std::move(a);
        auto d = b;
        auto e = std::make_unique<Rune>("e");
        std::print("[{} {}] ", a == nullptr, b.use_count());
    }
    std::print("[{}] ", b.use_count());
    b = std::make_shared<Rune>("f");
    std::println("| конец");
}
