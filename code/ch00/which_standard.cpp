// Какой стандарт компилятор включает ПО УМОЛЧАНИЮ?
// Здесь нарочно нет std::println — программа должна собираться даже без -std=c++23.
#include <iostream>

int main() {
    std::cout << "__cplusplus = " << __cplusplus << '\n';
}

// build: output-varies
