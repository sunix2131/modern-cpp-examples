// std::string вместо char*.
#include <print>
#include <string>

class Hero {
public:
    Hero(const std::string& name, int level) : name_{name}, level_{level} {}
    const std::string& name() const { return name_; }
    int level() const { return level_; }
    bool operator==(const Hero&) const = default;

private:
    std::string name_;
    int level_;
};

int main() {
    Hero a{"Ирма", 3};
    Hero b = a;
    Hero c{"Тан", 1};
    c = a;
    std::println("{} {} {}", b.name(), c.name(), a == c);
}
