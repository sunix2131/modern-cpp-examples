// Слоты сохранений в папке.
#include <filesystem>
#include <format>
#include <fstream>
#include <print>

namespace fs = std::filesystem;

fs::path next_slot(const fs::path& dir) {
    fs::create_directories(dir);
    for (int n = 1;; ++n) {                                   // первый свободный номер
        fs::path candidate = dir / std::format("slot{}.save", n);
        if (!fs::exists(candidate)) {
            return candidate;
        }
    }
}

void list_saves(const fs::path& dir) {
    if (!fs::exists(dir)) {
        std::println("сохранений нет");
        return;
    }
    for (const fs::directory_entry& entry : fs::directory_iterator{dir}) {
        if (entry.is_regular_file() && entry.path().extension() == ".save") {
            std::println("  {} — {} байт", entry.path().filename().string(), entry.file_size());
        }
    }
}

int main() {
    fs::path dir = fs::temp_directory_path() / "dungeon_slots_demo";
    fs::remove_all(dir);
    list_saves(dir);
    std::ofstream{next_slot(dir)} << "hero 1 1 10 0\n";
    std::ofstream{next_slot(dir)} << "hero 7 1 9 25\nchest 1\n";
    std::println("следующий слот: {}", next_slot(dir).filename().string());
    std::println("всего файлов: {}", std::distance(fs::directory_iterator{dir}, fs::directory_iterator{}));
    fs::remove_all(dir);
}
