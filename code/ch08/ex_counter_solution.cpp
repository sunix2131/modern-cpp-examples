// Счётчик горящих факелов.
#include <print>

class LitTorch {
public:
    LitTorch() { lit_count = lit_count + 1; }
    ~LitTorch() { lit_count = lit_count - 1; }
    LitTorch(const LitTorch&) = delete;              // копия «зажгла» бы факел без конструктора
    LitTorch& operator=(const LitTorch&) = delete;

    static int lit() { return lit_count; }

private:
    static inline int lit_count = 0;                 // один счётчик на весь класс
};

int main() {
    LitTorch hall;
    std::println("в зале: {}", LitTorch::lit());
    {
        LitTorch left;
        LitTorch right;
        std::println("в коридоре: {}", LitTorch::lit());
    }
    std::println("вернулись: {}", LitTorch::lit());
}
