// Параметр-«приемник» по значению + std::move.
#include <print>
#include <string>
#include <utility>
#include <vector>

struct Loud {
    std::string name;
    explicit Loud(const std::string& n) : name{n} {}
    Loud(const Loud& other) : name{other.name} { std::print("копия "); }
    Loud(Loud&& other) noexcept : name{std::move(other.name)} { std::print("перемещение "); }
};

class Party {
public:
    Party() { members_.reserve(10); }
    void join(Loud member) {                       // берем во владение
        members_.push_back(std::move(member));     // и перекладываем дальше
    }
    int size() const { return static_cast<int>(members_.size()); }

private:
    std::vector<Loud> members_;
};

int main() {
    Party party;
    Loud mage{"маг"};
    std::print("lvalue:  ");
    party.join(mage);                              // копия в параметр + перемещение в вектор
    std::println();
    std::print("move:    ");
    party.join(std::move(mage));                   // два перемещения, ни одной копии
    std::println();
    std::print("prvalue: ");
    party.join(Loud{"воин"});                      // одно перемещение
    std::println();
    std::println("в отряде {}", party.size());
}
