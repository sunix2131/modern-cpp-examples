// «Подземелье», глава 26: журнал партии — RAII-обёртка над файлом.
#pragma once

#include <chrono>
#include <format>
#include <fstream>
#include <string>
#include <utility>

namespace dungeon {

class GameLog {
public:
    explicit GameLog(const std::string& path);   // открывает файл, пишет «начало»
    ~GameLog();                                    // пишет итог и закрывает файл

    GameLog(const GameLog&) = delete;              // журнал один — копировать нельзя
    GameLog& operator=(const GameLog&) = delete;

    // Записать строку как std::println: формат проверяется при компиляции.
    template <typename... Args>
    void write(std::format_string<Args...> fmt, Args&&... args) {
        write_line(std::format(fmt, std::forward<Args>(args)...));
    }

    void write_line(const std::string& line);

private:
    std::ofstream file_;
    int lines_ = 0;
    std::chrono::steady_clock::time_point start_;
};

}  // namespace dungeon
