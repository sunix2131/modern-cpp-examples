// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <generator>
#include <print>

struct Lantern {
    Lantern() { std::println("фонарь зажжен"); }
    ~Lantern() { std::println("фонарь погас"); }
};

std::generator<int> rooms() {
    Lantern lantern;
    for (int room = 1; room <= 5; ++room) {
        std::println("вхожу в комнату {}", room);
        co_yield room;
    }
    std::println("все комнаты пройдены");
}

int main() {
    std::println("старт");
    for (int room : rooms()) {
        if (room == 2) {
            std::println("в комнате 2 дракон — бежим!");
            break;
        }
    }
    std::println("финиш");
}

// build: sanitize=address
