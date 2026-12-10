// Просили имя, а напечаталось больше.
#include <cstdio>
#include <string>
#include <string_view>

int main() {
    std::string full = "Ирма Отважная";
    std::string_view first_name = std::string_view{full}.substr(0, 8);   // «Ирма» — 8 байт
    std::puts(first_name.data());                                        // C-функция ждет '\0'
}
