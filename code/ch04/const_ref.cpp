// const& — «смотри, но не трогай»: без копии и без права менять.
#include <print>
#include <string>

void show_name(const std::string& name) {       // не копируем строку
    std::println("Герой: {} ({} байт)", name, name.size());
}

int main() {
    std::string hero = "Странник из Северных Холмов";
    show_name(hero);
}
