// Идеальная передача: std::forward сохраняет «можно забрать» или «только посмотреть».
#include <print>
#include <string>
#include <utility>

struct Loud {
    std::string name;
    explicit Loud(const std::string& n) : name{n} {}
    Loud(const Loud& other) : name{other.name} { std::print("копия "); }
    Loud(Loud&& other) noexcept : name{std::move(other.name)} { std::print("перемещение "); }
};

void keep(Loud value) {                       // конечный получатель: забирает к себе
    std::print("[{}] ", value.name);
}

template <typename T>
void relay(T&& arg) {                          // T&& в шаблоне — пересылающая ссылка
    keep(std::forward<T>(arg));                // передать дальше «как получили»
}

int main() {
    Loud sword{"меч"};
    std::print("lvalue:  ");
    relay(sword);                              // копия: sword нам ещё нужен
    std::println();
    std::print("rvalue:  ");
    relay(Loud{"щит"});                        // перемещение: временный можно забрать
    std::println();
    std::print("move:    ");
    relay(std::move(sword));                   // перемещение: разрешили забрать
    std::println();
}
