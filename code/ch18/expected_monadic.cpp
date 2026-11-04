// Цепочки над expected (C++23): and_then, transform, or_else.
#include <expected>
#include <print>
#include <string>

struct Hero {
    std::string name;
    int hp = 0;
};

std::expected<std::string, std::string> read_name(const std::string& line) {
    if (line.empty()) {
        return std::unexpected{"пустое имя"};
    }
    return line;
}

std::expected<Hero, std::string> make_hero(const std::string& name) {
    if (name.size() > 20) {
        return std::unexpected{"слишком длинное имя"};
    }
    return Hero{name, 10};
}

void show(const std::string& line) {
    auto result = read_name(line)
        .and_then(make_hero)                                     // шаг, который тоже может сорваться
        .transform([](const Hero& h) { return h.name + " (" + std::to_string(h.hp) + " HP)"; })
        .or_else([](const std::string& error) {                  // ошибку можно превратить в значение
            return std::expected<std::string, std::string>{"<" + error + ">"};
        });
    std::println("{}", *result);
}

int main() {
    show("Ирма");
    show("");
    show("Великий и Ужасный Ворон Каркающий");
}
