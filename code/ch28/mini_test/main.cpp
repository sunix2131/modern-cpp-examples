// Тесты на мини-фреймворке: проверяем маленькие правила игры.
#include "check.h"

#include <algorithm>
#include <string>

int clamp_hp(int hp, int max_hp) {
    return std::clamp(hp, 0, max_hp);
}

std::string trim_name(std::string name) {
    while (!name.empty() && name.back() == ' ') {
        name.pop_back();
    }
    return name;
}

TEST_CASE("здоровье не выходит за границы") {
    CHECK(clamp_hp(5, 10) == 5);
    CHECK(clamp_hp(-3, 10) == 0);
    CHECK(clamp_hp(15, 10) == 10);
}

TEST_CASE("пробелы в конце имени отрезаются") {
    CHECK(trim_name("Карл  ") == "Карл");
    CHECK(trim_name("") == "");
    CHECK(trim_name("   ").empty());
}

int main() {
    return mini_test::run_all();
}
