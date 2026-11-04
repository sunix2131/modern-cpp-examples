// Размер структуры — не сумма полей: выравнивание добавляет пустоты.
#include <print>

struct Loose {          // поля вперемешку
    char rank;          // 1 байт + 7 пустых
    double weight;      // 8 байт
    char grade;         // 1 байт + 7 пустых в конце
};

struct Tight {          // те же поля, крупные — первыми
    double weight;
    char rank;
    char grade;         // 2 байта + 6 пустых в конце
};

int main() {
    std::println("sizeof(Loose) = {}", sizeof(Loose));
    std::println("sizeof(Tight) = {}", sizeof(Tight));
}
