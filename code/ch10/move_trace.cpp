// Конструктор перемещения: забрать внутренности вместо копирования.
#include <print>
#include <string>
#include <utility>

class Bag {
public:
    explicit Bag(const std::string& label) : label_{label} { std::println("  создан: {}", label_); }
    Bag(const Bag& other) : label_{other.label_} { std::println("  копия: {}", label_); }
    Bag(Bag&& other) noexcept : label_{std::move(other.label_)} {
        std::println("  перемещение: {}", label_);
    }
    Bag& operator=(const Bag& other) {
        label_ = other.label_;
        std::println("  копирующее присваивание: {}", label_);
        return *this;
    }
    Bag& operator=(Bag&& other) noexcept {
        label_ = std::move(other.label_);
        std::println("  перемещающее присваивание: {}", label_);
        return *this;
    }
    ~Bag() = default;

    const std::string& label() const { return label_; }

private:
    std::string label_;
};

Bag make_bag() { return Bag{"новая"}; }

int main() {
    std::println("1) Bag b = a;");
    Bag a{"сумка"};
    Bag b = a;
    std::println("2) Bag c = std::move(a);");
    Bag c = std::move(a);
    std::println("   a теперь: '{}'", a.label());
    std::println("3) b = make_bag();");
    b = make_bag();
    std::println("4) c = b; и c = std::move(b);");
    c = b;
    c = std::move(b);
}
