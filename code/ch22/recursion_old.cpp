// Разбор пакета рекурсией — «первый и остальные».
#include <print>

int sum() {                                  // конец рекурсии: аргументов не осталось
    return 0;
}

template <typename First, typename... Rest>
int sum(First first, Rest... rest) {
    return first + sum(rest...);             // откусили первый, остальные — дальше
}

int main() {
    std::println("{}", sum(1, 2, 3, 4));
}
