// «Подземелье», глава 22: сохранение и загрузка. Ошибка загрузки — не bool, а объяснение.
#pragma once

#include "game.h"

#include <expected>
#include <filesystem>
#include <string>

namespace dungeon {

struct LoadError {
    int line = 0;              // номер строки файла; 0 — файл не открылся
    std::string reason;
};

bool save_game(const Game& game, const std::filesystem::path& path);

// Либо новая партия, либо объяснение, что не так. Текущая игра не трогается.
[[nodiscard]] std::expected<Game, LoadError> load_game(const Level& level, const std::filesystem::path& path);

}  // namespace dungeon
