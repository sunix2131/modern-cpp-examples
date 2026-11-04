// string_view — окно на чужие символы: не копирует и не владеет.
#include <print>
#include <string>
#include <string_view>

bool is_command(std::string_view text, std::string_view cmd) {   // принимает что угодно текстовое
    return text.starts_with(cmd);
}

int main() {
    std::string line = "идти на север";
    std::string_view view = line;                    // окно на весь текст
    std::string_view verb = view.substr(0, 8);       // окно на «идти» (8 байт UTF-8) — без копии
    view.remove_prefix(verb.size() + 1);             // сдвинуть левую раму окна

    std::println("глагол: [{}], остаток: [{}]", verb, view);
    std::println("{} {} {}", is_command(line, "идти"), is_command("взять меч", "взять"),
                 is_command(verb, "бежать"));
    std::println("sizeof(string_view) = {}", sizeof(std::string_view));
}
