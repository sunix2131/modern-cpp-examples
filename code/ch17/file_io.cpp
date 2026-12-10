// Запись и чтение файла: проверяем, открылся ли, и читаем построчно и по словам.
#include <filesystem>
#include <fstream>
#include <print>
#include <string>

int main() {
    auto path = std::filesystem::temp_directory_path() / "dungeon_scores.txt";
    {
        std::ofstream out{path};
        if (!out) {
            std::println("не удалось открыть {}", path.string());
            return 1;
        }
        out << "Ирма 120\n" << "Тан 85\n" << "Ворон 230\n";
    }

    std::ifstream in{path};
    std::string name;
    int score = 0;
    int best = 0;
    while (in >> name >> score) {                   // >> читает слово, потом число
        std::println("{:<6} {:>4}", name, score);
        best = score > best ? score : best;
    }
    std::println("лучший счет: {}", best);

    std::ifstream missing{"/нет/такой/папки/файл.txt"};
    std::println("открылся несуществующий? {}", static_cast<bool>(missing));
    std::filesystem::remove(path);
}
