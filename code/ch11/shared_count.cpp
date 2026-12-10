// std::shared_ptr: несколько хозяев, последний уходящий удаляет.
#include <memory>
#include <print>
#include <string>

struct Campfire {
    std::string where;
    explicit Campfire(const std::string& w) : where{w} { std::println("  костер разожжен: {}", where); }
    ~Campfire() { std::println("  костер потушен: {}", where); }
};

int main() {
    std::shared_ptr<Campfire> mage = std::make_shared<Campfire>("поляна");
    std::println("греются: {}", mage.use_count());
    {
        std::shared_ptr<Campfire> warrior = mage;          // копия — еще один хозяин
        auto thief = warrior;
        std::println("греются: {}", mage.use_count());
    }                                                       // двое ушли — костер горит
    std::println("греются: {}", mage.use_count());
    mage.reset();                                           // ушел последний
    std::println("все ушли");
}
