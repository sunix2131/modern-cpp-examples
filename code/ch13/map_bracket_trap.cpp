// map[key] при чтении создает элемент.
#include <map>
#include <print>
#include <string>

int main() {
    std::map<std::string, int> kills{{"гоблин", 3}};
    std::println("крыс убито: {}", kills["крыса"]);   // так нельзя: чтение через []
    std::println("видов в журнале: {}", kills.size());  // откуда взялась крыса?

    std::println("орков: {}", kills.contains("орк") ? kills.at("орк") : 0);   // так можно
    std::println("видов в журнале: {}", kills.size());
}
