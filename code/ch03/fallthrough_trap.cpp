// Забытый break — выполнение «проваливается» в следующий case.
#include <print>

int main() {
    char command = 'w';
    switch (command) {
        case 'w':
            std::println("вверх");   // так нельзя: break забыт
        case 's':
            std::println("вниз");
            break;
    }
}

// build: expect-diagnostic flags=-Wimplicit-fallthrough
