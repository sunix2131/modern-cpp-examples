// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include "mini_test/check.h"

#include <string>
#include <vector>

int calls = 0;

int roll() {
    return ++calls;
}

TEST_CASE("первый") {
    CHECK(roll() == 1);
    CHECK(roll() == 3);
}

TEST_CASE("второй") {
    std::vector<std::string> bag{"меч"};
    CHECK(bag.size() == 1);
    CHECK(roll() == 3);
}

int main() {
    return mini_test::run_all();
}

// build: exit-code=1
