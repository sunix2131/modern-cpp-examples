// std::filesystem: пути, папки, перечисление файлов.
#include <filesystem>
#include <fstream>
#include <print>

namespace fs = std::filesystem;                       // короткое имя для длинного пространства

int main() {
    fs::path base = fs::temp_directory_path() / "dungeon_saves";
    fs::create_directories(base / "slot1");           // создаст и промежуточные папки
    std::ofstream{base / "slot1" / "hero.txt"} << "Ирма\n";
    std::ofstream{base / "slot1" / "map.txt"} << "#####\n";

    fs::path file = base / "slot1" / "hero.txt";
    std::println("имя файла: {}", file.filename().string());
    std::println("без расширения: {}, расширение: {}", file.stem().string(), file.extension().string());
    std::println("папка: {}", file.parent_path().filename().string());
    std::println("существует? {}, размер: {} байт", fs::exists(file), fs::file_size(file));

    int count = 0;
    for (const fs::directory_entry& entry : fs::directory_iterator{base / "slot1"}) {
        count = count + (entry.is_regular_file() ? 1 : 0);
    }
    std::println("файлов в slot1: {}", count);

    std::println("удалено объектов: {}", fs::remove_all(base));
}
