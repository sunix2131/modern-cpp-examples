// std::ofstream — RAII-обёртка над файлом: закрывается сам.
#include <filesystem>
#include <fstream>
#include <print>
#include <string>

int main() {
    std::filesystem::path log_path = std::filesystem::temp_directory_path() / "dungeon_log.txt";
    {
        std::ofstream log{log_path};                 // открыли файл
        log << "Игра началась\n";
        log << "Герой нашёл сундук\n";
    }                                                // закрыли сами: деструктор ofstream

    std::ifstream in{log_path};                      // читаем обратно
    std::string line;
    while (std::getline(in, line)) {
        std::println("журнал: {}", line);
    }
    std::filesystem::remove(log_path);
}
