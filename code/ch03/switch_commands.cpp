// switch: выбор по значению.
#include <print>

void react(char command) {
    switch (command) {
        case 'w': std::println("вверх"); break;
        case 's': std::println("вниз"); break;
        case 'a': std::println("влево"); break;
        case 'd': std::println("вправо"); break;
        case 'Q':
            [[fallthrough]];          // нарочно идем дальше: Q и q — одно и то же
        case 'q': std::println("выход"); break;
        default:  std::println("непонятная команда '{}'", command); break;
    }
}

int main() {
    react('w');
    react('d');
    react('Q');
    react('x');
}
