// Член гильдии знает о ней, но не владеет.
#include <memory>
#include <print>
#include <string>
#include <vector>

struct Guild;

struct Member {
    std::string name;
    Guild* guild = nullptr;               // наблюдатель: гильдия переживает своих членов
    ~Member() { std::println("{} покидает гильдию", name); }
};

struct Guild {
    std::string title;
    std::vector<std::unique_ptr<Member>> members;     // а гильдия — единственный хозяин
    ~Guild() { std::println("гильдия {} распущена", title); }
};

void found_guild() {
    Guild guild;
    guild.title = "Вороны";
    for (const char* name : {"Ирма", "Тан"}) {
        auto m = std::make_unique<Member>();
        m->name = name;
        m->guild = &guild;
        guild.members.push_back(std::move(m));
    }
    std::println("в гильдии {}: {}", guild.title, guild.members.size());
}

int main() {
    found_guild();
    std::println("игра окончена");
}
