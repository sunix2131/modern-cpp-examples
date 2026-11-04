// Под капотом: лямбда — это объект класса с operator().
#include <print>

// Примерно такой класс компилятор пишет для [limit](int p) { return p <= limit; }
class AffordableLambda {
public:
    explicit AffordableLambda(int limit) : limit_{limit} {}
    bool operator()(int p) const { return p <= limit_; }   // «вызов» объекта
private:
    int limit_;                                             // захваченное — это поле
};

int main() {
    int budget = 20;
    auto lambda = [budget](int p) { return p <= budget; };
    AffordableLambda handmade{budget};

    std::println("{} {}", lambda(15), handmade(15));
    std::println("{} {}", lambda(40), handmade(40));
    std::println("sizeof лямбды: {}, sizeof класса: {}", sizeof(lambda), sizeof(handmade));
}
