// Конюшня владеет лошадьми и может их продать.
#include <memory>
#include <print>
#include <string>
#include <utility>
#include <vector>

struct Horse {
    std::string name;
    explicit Horse(const std::string& n) : name{n} {}
    ~Horse() { std::println("  {} покидает игру", name); }
};

class Stable {
public:
    Horse& add(const std::string& name) {
        horses_.push_back(std::make_unique<Horse>(name));
        return *horses_.back();
    }

    Horse* find(const std::string& name) {                  // наблюдатель или nullptr
        for (auto& h : horses_) {
            if (h->name == name) {
                return h.get();
            }
        }
        return nullptr;
    }

    std::unique_ptr<Horse> sell(const std::string& name) {  // отдаём владение покупателю
        for (std::size_t i = 0; i < horses_.size(); ++i) {
            if (horses_[i]->name == name) {
                std::unique_ptr<Horse> sold = std::move(horses_[i]);
                horses_.erase(horses_.begin() + static_cast<std::ptrdiff_t>(i));
                return sold;
            }
        }
        return nullptr;
    }

    std::size_t size() const { return horses_.size(); }

private:
    std::vector<std::unique_ptr<Horse>> horses_;
};

int main() {
    Stable stable;
    stable.add("Буран");
    Horse& star = stable.add("Звезда");
    star.name = star.name + " Быстрая";

    std::println("есть Буран? {}", stable.find("Буран") != nullptr);
    {
        std::unique_ptr<Horse> mine = stable.sell("Буран");
        std::println("купили: {}, в конюшне {}", mine->name, stable.size());
    }
    std::println("есть Буран? {}", stable.find("Буран") != nullptr);
    std::println("конец");
}
