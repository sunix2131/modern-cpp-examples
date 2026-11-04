// Деструкторы молчат. Почему?
#include <memory>
#include <print>
#include <string>
#include <vector>

struct Guild;

struct Member {
    std::string name;
    std::shared_ptr<Guild> guild;
    ~Member() { std::println("{} покидает гильдию", name); }
};

struct Guild {
    std::string title;
    std::vector<std::shared_ptr<Member>> members;
    ~Guild() { std::println("гильдия {} распущена", title); }
};

void found_guild() {
    auto guild = std::make_shared<Guild>();
    guild->title = "Вороны";
    for (const char* name : {"Ирма", "Тан"}) {
        auto m = std::make_shared<Member>();
        m->name = name;
        m->guild = guild;
        guild->members.push_back(m);
    }
    std::println("в гильдии {}: {}", guild->title, guild->members.size());
}

int main() {
    found_guild();
    std::println("игра окончена");
}

// build: expect-sanitizer=address:detected_memory_leaks
