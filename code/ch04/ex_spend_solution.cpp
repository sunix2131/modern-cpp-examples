// Потратить золото, если хватает.
#include <print>

bool spend(int& gold, int price) {
    if (gold < price) {
        return false;
    }
    gold = gold - price;
    return true;
}

int main() {
    int gold = 30;
    bool bought_sword = spend(gold, 25);
    bool bought_shield = spend(gold, 25);
    std::println("меч: {}, щит: {}, осталось: {}", bought_sword, bought_shield, gold);
}
