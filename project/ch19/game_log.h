// «Подземелье», глава 19: журнал партии — RAII-обёртка над файлом.
#pragma once

#include <chrono>
#include <fstream>
#include <string>

namespace dungeon {

class GameLog {
public:
    explicit GameLog(const std::string& path);   // открывает файл, пишет «начало»
    ~GameLog();                                    // пишет итог и закрывает файл

    GameLog(const GameLog&) = delete;              // журнал один — копировать нельзя
    GameLog& operator=(const GameLog&) = delete;

    void write(const std::string& line);

private:
    std::ofstream file_;
    int lines_ = 0;
    std::chrono::steady_clock::time_point start_;
};

}  // namespace dungeon
