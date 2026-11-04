// Специализация шаблона класса и перегрузка вместо специализации функции.
#include <print>
#include <string>

template <typename T>
struct TypeName {                                    // общий случай
    static std::string get() { return "что-то"; }
};

template <>
struct TypeName<int> {                               // специализация: особая версия для int
    static std::string get() { return "целое"; }
};

template <>
struct TypeName<std::string> {
    static std::string get() { return "строка"; }
};

template <typename T>
void show(const T& value) {
    std::println("{} — {}", value, TypeName<T>::get());
}

std::string yes_no(bool value) { return value ? "да" : "нет"; }   // обычная перегрузка …

template <typename T>
std::string yes_no(const T& value) { return value ? "есть" : "пусто"; }   // … и шаблон

int main() {
    show(42);
    show(std::string{"меч"});
    show(2.5);
    std::println("{} {} {}", yes_no(true), yes_no(3), yes_no(std::string{}.size()));
}
