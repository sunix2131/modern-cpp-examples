// Свой make_unique: пакет + идеальная передача = как устроены make_unique и emplace_back.
#include <memory>
#include <print>
#include <string>
#include <utility>
#include <vector>

struct Monster {
    std::string name;
    int x = 0;
    int y = 0;
    int hp = 0;
    Monster(std::string n, int px, int py, int h) : name{std::move(n)}, x{px}, y{py}, hp{h} {
        std::println("  создан {} в ({}, {}) с {} HP", name, x, y, hp);
    }
};

template <typename T, typename... Args>
std::unique_ptr<T> spawn(Args&&... args) {
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));   // ... разворачивает пакет
}

int main() {
    auto goblin = spawn<Monster>("гоблин", 3, 3, 5);
    std::vector<Monster> horde;
    horde.reserve(2);
    horde.emplace_back("крыса", 4, 1, 4);              // emplace_back устроен так же
    horde.emplace_back(std::string{"тролль"}, 6, 3, 7);
    std::println("в орде {}", horde.size());
}
