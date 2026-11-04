// Выравнивание: адрес объекта должен быть кратен alignof его типа.
#include <print>

int main() {
    std::println("alignof(char)   = {}", alignof(char));
    std::println("alignof(short)  = {}", alignof(short));
    std::println("alignof(int)    = {}", alignof(int));
    std::println("alignof(double) = {}", alignof(double));

    double price = 9.5;
    std::println("адрес price кратен 8? {}",
                 reinterpret_cast<unsigned long long>(&price) % alignof(double) == 0);
}
