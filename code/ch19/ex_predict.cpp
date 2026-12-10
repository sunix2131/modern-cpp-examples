// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <print>
#include <string>

template <typename T>
struct Counter {
    static inline int created = 0;            // у каждой инстанции — свой счетчик!
    Counter() { created = created + 1; }
};

template <typename T>
T pick(T a, T b, bool first) {
    return first ? a : b;
}

std::string pick(std::string a, std::string b, bool) {      // обычная функция, не шаблон
    return a + b;
}

int main() {
    Counter<int> a;
    Counter<int> b;
    Counter<double> c;
    Counter<char> d;
    Counter<char> e;
    Counter<char> f;
    std::println("{} {} {}", Counter<int>::created, Counter<double>::created, Counter<char>::created);

    std::println("{}", pick(1, 2, false));
    std::println("{}", pick<double>(1, 2.5, true));
    std::println("{}", pick(std::string{"огне"}, std::string{"шар"}, true));
}
