// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <print>
#include <string>
#include <utility>
#include <vector>

struct Gem {
    std::string name;
    explicit Gem(const std::string& n) : name{n} {}
    Gem(const Gem& other) : name{other.name} { std::print("C "); }
    Gem(Gem&& other) noexcept : name{std::move(other.name)} { std::print("M "); }
};

Gem polish(Gem g) {
    g.name = g.name + "*";
    return g;
}

int main() {
    std::vector<Gem> pouch;
    pouch.reserve(10);                   // место заранее: рост не помешает подсчету

    Gem ruby{"рубин"};
    const Gem opal{"опал"};

    pouch.push_back(ruby);
    pouch.push_back(std::move(ruby));
    pouch.push_back(std::move(opal));
    pouch.push_back(Gem{"топаз"});
    Gem shiny = polish(Gem{"агат"});
    std::println("| {} '{}' {}", pouch.size(), ruby.name, shiny.name);
}
