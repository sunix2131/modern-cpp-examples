// std::variant — «одно из»: награда — либо золото, либо предмет, либо опыт.
#include <print>
#include <string>
#include <variant>
#include <vector>

struct Gold { int amount; };
struct Item { std::string name; };
struct Experience { int points; };

using Reward = std::variant<Gold, Item, Experience>;

struct Describe {                                         // посетитель: по версии на каждый тип
    std::string operator()(const Gold& g) const { return std::to_string(g.amount) + " золота"; }
    std::string operator()(const Item& i) const { return "предмет «" + i.name + "»"; }
    std::string operator()(const Experience& e) const { return std::to_string(e.points) + " опыта"; }
};

int main() {
    std::vector<Reward> chest{Gold{25}, Item{"меч"}, Experience{100}};
    for (const Reward& r : chest) {
        std::println("награда: {}", std::visit(Describe{}, r));
    }

    Reward r = Gold{5};
    std::println("сейчас золото? {} (индекс {})", std::holds_alternative<Gold>(r), r.index());
    r = Item{"щит"};                                      // теперь это предмет
    if (const Item* item = std::get_if<Item>(&r)) {
        std::println("а теперь предмет: {}", item->name);
    }
    try {
        std::get<Gold>(r);                                // спросили не то
    } catch (const std::bad_variant_access&) {
        std::println("get<Gold>: там не золото");
    }
}
