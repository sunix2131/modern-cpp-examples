// print и println пишут не только на экран, но и в файл (C++23).
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <print>
#include <string>

int main() {
    auto path = std::filesystem::temp_directory_path() / "dungeon_print.txt";
    {
        std::ofstream out{path};
        std::println(out, "уровень {}", 1);           // в поток ofstream
        std::println(out, "золото {:>5}", 25);
    }
    std::ifstream in{path};
    std::string line;
    while (std::getline(in, line)) {
        std::println("прочитано: [{}]", line);
    }
    std::filesystem::remove(path);
}
