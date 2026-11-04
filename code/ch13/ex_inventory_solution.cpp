// Инвентарь со счётчиками.
#include <map>
#include <print>
#include <string>

class Inventory {
public:
    void add(const std::string& item, int count) {
        if (count > 0) {
            counts_[item] += count;                    // [] здесь уместен: создать или дополнить
        }
    }

    bool remove(const std::string& item, int count) {
        auto it = counts_.find(item);
        if (it == counts_.end() || it->second < count) {
            return false;                              // нет или не хватает
        }
        it->second -= count;
        if (it->second == 0) {
            counts_.erase(it);                         // нулевых записей не держим
        }
        return true;
    }

    int count(const std::string& item) const {
        auto it = counts_.find(item);
        return it == counts_.end() ? 0 : it->second;
    }

    void print() const {
        for (const auto& [item, n] : counts_) {
            std::println("  {} × {}", item, n);
        }
    }

private:
    std::map<std::string, int> counts_;               // по алфавиту — печать сразу красивая
};

int main() {
    Inventory bag;
    bag.add("стрела", 20);
    bag.add("зелье", 2);
    bag.add("стрела", 5);
    std::println("продали 3 зелья? {}", bag.remove("зелье", 3));
    std::println("выпили 2 зелья? {}", bag.remove("зелье", 2));
    std::println("стрел: {}, зелий: {}", bag.count("стрела"), bag.count("зелье"));
    bag.print();
}
