// Три цикла: while, for, do…while; break и continue.
#include <print>

int main() {
    int torch = 3;
    while (torch > 0) {                 // пока условие истинно
        std::println("Факел горит: {}", torch);
        torch = torch - 1;
    }

    for (int step = 1; step <= 5; ++step) {   // начало; условие; шаг
        if (step == 2) {
            continue;                   // пропустить остаток тела, перейти к шагу 3
        }
        if (step == 4) {
            break;                      // выйти из цикла совсем
        }
        std::println("Шаг {}", step);
    }

    int attempts = 0;
    do {                                // тело выполнится хотя бы раз
        attempts = attempts + 1;
        std::println("Попытка {}", attempts);
    } while (attempts < 2);
}
