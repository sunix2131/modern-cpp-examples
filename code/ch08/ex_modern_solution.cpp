// Ни одной ручной уборки.
#include <filesystem>
#include <format>
#include <fstream>
#include <print>
#include <string>

bool save_game(const std::filesystem::path& name, int hp) {
    std::ofstream file{name};                 // файл закроется сам
    if (!file) {
        return false;
    }
    std::string text = std::format("hp={}", hp);   // память строки освободится сама
    file << text;
    return static_cast<bool>(file);
}

int main() {
    auto path = std::filesystem::temp_directory_path() / "dungeon_save.txt";
    std::println("сохранено: {}", save_game(path, 10));
    std::ifstream in{path};
    std::string line;
    std::getline(in, line);
    std::println("в файле: {}", line);
    std::filesystem::remove(path);
}
