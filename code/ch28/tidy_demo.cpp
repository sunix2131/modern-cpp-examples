// Код собирается без единого предупреждения — а clang-tidy находит три проблемы.
#include <print>
#include <string>
#include <utility>
#include <vector>

struct Hero {
    std::string name;
    std::vector<std::string> bag;
};

Hero make_hero(std::string name) {
    Hero hero{std::move(name), {}};
    std::println("создан герой, байт в имени: {}", name.size());   // name уже отдали
    return hero;
}

int count_potions(const std::vector<std::string>& bag) {
    int count = 0;
    for (std::size_t i = 0; i < bag.size(); ++i) {     // старый цикл по индексу
        if (bag[i] == "зелье") {
            ++count;
        }
    }
    return count;
}

int main() {
    Hero hero = make_hero("Арья");
    hero.bag.push_back("зелье");
    int* best = 0;                                     // ноль вместо nullptr
    std::println("{} {}", count_potions(hero.bag), best == nullptr);
}

// build: no-run
