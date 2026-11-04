// Так выглядит провал: тест нашёл ошибку в «лечении».
#include "mini_test/check.h"

int heal(int hp, int amount, int max_hp) {
    return hp + amount > max_hp ? max_hp : hp + amount;   // а если amount < 0?
}

TEST_CASE("лечение не превышает максимум") {
    CHECK(heal(8, 5, 10) == 10);
    CHECK(heal(3, 2, 10) == 5);
}

TEST_CASE("отрицательное лечение не ранит") {
    CHECK(heal(5, -3, 10) == 5);            // упадёт: heal вернёт 2
    CHECK(heal(0, -1, 10) >= 0);            // упадёт: heal вернёт -1
}

int main() {
    return mini_test::run_all();
}

// build: exit-code=1
