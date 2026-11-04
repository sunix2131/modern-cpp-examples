// size() считает байты, а не буквы.
#include <print>
#include <string>

int main() {
    std::string en = "Dragon";
    std::string ru = "Дракон";
    std::println("{}: size() = {}", en, en.size());
    std::println("{}: size() = {}", ru, ru.size());
    std::println("ru[0] как число: {}", static_cast<int>(static_cast<unsigned char>(ru[0])));
}
