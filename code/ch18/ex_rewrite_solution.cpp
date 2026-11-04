// optional или наблюдатель.
#include <algorithm>
#include <optional>
#include <print>
#include <string>
#include <vector>

struct Position {
    int x = 0;
    int y = 0;
    bool operator==(const Position&) const = default;
};

struct Monster {
    std::string name;
    Position position;
    int hp = 0;
};

// 1) Копия монстра или ничего: годится, чтобы посмотреть.
std::optional<Monster> find_copy(const std::vector<Monster>& all, Position p) {
    auto it = std::ranges::find(all, p, &Monster::position);
    if (it == all.end()) {
        return std::nullopt;
    }
    return *it;
}

// 2) Указатель-наблюдатель на настоящего монстра: годится, чтобы изменить.
Monster* find_live(std::vector<Monster>& all, Position p) {
    auto it = std::ranges::find(all, p, &Monster::position);
    return it != all.end() ? &*it : nullptr;
}

int main() {
    std::vector<Monster> all{{"гоблин", {3, 3}, 5}, {"крыса", {4, 1}, 2}};

    if (auto m = find_copy(all, {3, 3})) {
        m->hp = 0;                                     // меняем копию — оригинал цел
        std::println("копия: {} {} HP, оригинал {} HP", m->name, m->hp, all[0].hp);
    }
    if (Monster* m = find_live(all, {4, 1})) {
        m->hp = m->hp - 1;                             // меняем настоящего
        std::println("настоящая крыса: {} HP", all[1].hp);
    }
    std::println("на (9, 9): {}", find_copy(all, {9, 9}).has_value());
}
