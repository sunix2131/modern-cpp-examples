// Ошибка «где-то глубоко» — в теле шаблона, а не в нашем вызове.
#include <algorithm>
#include <string>
#include <vector>

struct Monster {
    std::string name;
    int hp = 0;
};

int main() {
    std::vector<Monster> horde{{"гоблин", 5}, {"крыса", 2}};
    std::sort(horde.begin(), horde.end());         // как сравнивать монстров?
}

// build: expect-error
