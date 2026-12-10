// Владение можно передать: фабрика возвращает, приемник забирает.
#include <memory>
#include <print>
#include <string>
#include <utility>

struct Monster {
    std::string name;
    explicit Monster(const std::string& n) : name{n} { std::println("  + {}", name); }
    ~Monster() { std::println("  - {}", name); }
};

std::unique_ptr<Monster> summon(const std::string& name) {      // фабрика: отдает владение
    return std::make_unique<Monster>(name);
}

void banish(std::unique_ptr<Monster> monster) {                 // приемник: забирает владение
    std::println("  изгоняем {}", monster->name);
}                                                               // и удаляет здесь

int main() {
    auto imp = summon("бес");
    std::println("бес у нас? {}", imp != nullptr);
    banish(std::move(imp));                                     // отдали насовсем
    std::println("бес у нас? {}", imp != nullptr);
    std::println("конец");
}
