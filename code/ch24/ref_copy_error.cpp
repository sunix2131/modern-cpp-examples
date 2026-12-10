// Ловушка: функция ждет int&, а поток передает копию — сборка падает.
#include <thread>

void add_gold(int& purse, int amount) {
    purse += amount;
}

int main() {
    int purse = 10;
    std::jthread t{add_gold, purse, 5};     // нужно std::ref(purse)
}

// build: expect-error
