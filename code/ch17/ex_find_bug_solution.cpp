// Окну не хватает завершающего нуля.
#include <cstdio>
#include <print>
#include <string>
#include <string_view>

int main() {
    std::string full = "Ирма Отважная";
    std::string_view first_name = std::string_view{full}.substr(0, 8);

    std::println("{}", first_name);                  // 1) печатать средствами C++ — они знают размер
    std::string copy{first_name};                    // 2) нужна C-строка — сделай настоящую строку
    std::puts(copy.c_str());
    std::printf("%.*s\n", static_cast<int>(first_name.size()), first_name.data());   // 3) или передай длину
}
