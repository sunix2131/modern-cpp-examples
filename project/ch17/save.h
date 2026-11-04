// «Подземелье», глава 17: сохранение и загрузка партии в текстовый файл.
#pragma once

#include "game.h"

#include <filesystem>

namespace dungeon {

bool save_game(const Game& game, const std::filesystem::path& path);
bool load_game(Game& game, const std::filesystem::path& path);   // false — файл не прочитан

}  // namespace dungeon
