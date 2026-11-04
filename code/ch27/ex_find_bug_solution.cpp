// auto&& сохраняет ссылку, auto делает копию.
#include <print>
#include <string>
#include <utility>
#include <vector>

class Bag {
public:
    template <typename Self>
    auto&& first(this Self&& self) {     // auto&&, а не auto
        return std::forward_like<Self>(self.items_.front());
    }

    void add(std::string item) { items_.push_back(std::move(item)); }

private:
    std::vector<std::string> items_;
};

int main() {
    Bag bag;
    bag.add("меч");
    bag.first() += " +1";
    std::println("{}", bag.first());
}
