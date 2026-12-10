// Вектор умных указателей: убрали элемент — объект удален.
#include <memory>
#include <print>
#include <string>
#include <utility>
#include <vector>

struct Monster {
    std::string name;
    int hp;
    Monster(const std::string& n, int h) : name{n}, hp{h} {}
    ~Monster() { std::println("  повержен: {}", name); }
};

int main() {
    std::vector<std::unique_ptr<Monster>> horde;
    horde.push_back(std::make_unique<Monster>("гоблин", 3));
    horde.push_back(std::make_unique<Monster>("орк", 8));
    horde.push_back(std::make_unique<Monster>("крыса", 1));

    for (auto& m : horde) {                      // по ссылке: unique_ptr не копируется
        m->hp = m->hp - 3;
    }
    std::vector<std::unique_ptr<Monster>> alive;
    for (auto& m : horde) {
        if (m->hp > 0) {
            alive.push_back(std::move(m));       // живых перекладываем
        }
    }
    std::println("удар по всем! убираем павших:");
    horde = std::move(alive);                    // старые элементы удаляются — с ними павшие
    std::println("в живых: {}", horde.size());
    for (const auto& m : horde) {
        std::println("  {} ({} HP)", m->name, m->hp);
    }
    std::println("конец");
}
