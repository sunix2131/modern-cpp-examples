// «Подземелье», глава 27: реализация журнала.
#include "game_log.h"

#include <format>

namespace dungeon {

GameLog::GameLog(const std::string& path)
    : file_{path}, start_{std::chrono::steady_clock::now()} {
    file_ << "=== партия началась ===\n";
}

GameLog::~GameLog() {
    auto seconds = std::chrono::duration_cast<std::chrono::seconds>(
        std::chrono::steady_clock::now() - start_);
    file_ << std::format("=== партия окончена: {} записей, {} с ===\n", lines_, seconds.count());
}   // file_ закроется сам — это деструктор std::ofstream

void GameLog::write_line(const std::string& line) {
    lines_ = lines_ + 1;
    file_ << line << '\n';
}

}  // namespace dungeon
