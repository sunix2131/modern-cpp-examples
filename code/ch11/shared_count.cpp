// std::shared_ptr: несколько хозяев, последний уходящий удаляет.
#include <memory>
#include <print>
#include <string>

struct Campfire {
    std::string where;
    explicit Campfire(const std::string& w) : where{w} { std::println("  костёр разожжён: {}", where); }
    ~Campfire() { std::println("  костёр потушен: {}", where); }
};

int main() {
    std::shared_ptr<Campfire> mage = std::make_shared<Campfire>("поляна");
    std::println("греются: {}", mage.use_count());
    {
        std::shared_ptr<Campfire> warrior = mage;          // копия — ещё один хозяин
        auto thief = warrior;
        std::println("греются: {}", mage.use_count());
    }                                                       // двое ушли — костёр горит
    std::println("греются: {}", mage.use_count());
    mage.reset();                                           // ушёл последний
    std::println("все ушли");
}
