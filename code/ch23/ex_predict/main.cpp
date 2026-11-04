// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
import std;
import counter;

int helper() {                          // своя helper — а в модуле тоже есть helper
    return 1;
}

int main() {
    int a = next();
    int b = next();
    std::println("{} {} {}", a, b, helper());
    std::println("{}", start);
#ifdef START
    std::println("START = {}", START);
#else
    std::println("START не видно");
#endif
}
