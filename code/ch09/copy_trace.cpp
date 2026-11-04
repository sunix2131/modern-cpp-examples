// Когда вызывается конструктор копирования, а когда — присваивание.
#include <print>
#include <string>

class Scroll {
public:
    explicit Scroll(const std::string& text) : text_{text} { std::println("  создан: {}", text_); }
    Scroll(const Scroll& other) : text_{other.text_} {
        std::println("  копия (конструктор): {}", text_);
    }
    Scroll& operator=(const Scroll& other) {
        text_ = other.text_;
        std::println("  копия (присваивание): {}", text_);
        return *this;
    }
    ~Scroll() { std::println("  уничтожен: {}", text_); }

private:
    std::string text_;
};

void read_copy(Scroll) {}              // по значению — копия (имя параметра не нужно)
void read_ref(const Scroll&) {}        // по ссылке — без копии

int main() {
    std::println("1) создание");
    Scroll fire{"огонь"};
    std::println("2) Scroll b = fire;");
    Scroll b = fire;
    std::println("3) b = ice;");
    Scroll ice{"лёд"};
    b = ice;
    std::println("4) передача по значению");
    read_copy(fire);
    std::println("5) передача по ссылке");
    read_ref(fire);
    std::println("6) конец main");
}
