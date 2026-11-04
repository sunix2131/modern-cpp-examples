// Проверяем размер и смещения полей.
#include <cstddef>
#include <print>

struct Item {
    char rank;
    int price;
    char grade;
    double weight;
};

int main() {
    std::println("sizeof(Item) = {}", sizeof(Item));
    std::println("rank {}, price {}, grade {}, weight {}",
                 offsetof(Item, rank), offsetof(Item, price),
                 offsetof(Item, grade), offsetof(Item, weight));
}
