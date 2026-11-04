// «Подземелье», глава 27: ядро игры как модуль.
// Заголовки остались — реализация в .cpp не изменилась. Модуль-обёртка
// включает их в глобальный фрагмент и выставляет наружу только то, что
// нужно программе. Макросы и служебные имена внутри модуля и останутся.
module;

#include "autosave.h"
#include "game.h"
#include "game_log.h"
#include "level_check.h"
#include "save.h"

export module dungeon;

export namespace dungeon {

// Типы
using dungeon::AutoSaver;
using dungeon::Command;
using dungeon::Game;
using dungeon::GameLog;
using dungeon::Hero;
using dungeon::Level;
using dungeon::LoadError;
using dungeon::Position;

// Данные первого уровня
using dungeon::first_level;
using dungeon::hero_start;

// Правила
using dungeon::draw;
using dungeon::drop_junk;
using dungeon::first_chest_loot;
using dungeon::load_game;
using dungeon::parse_command;
using dungeon::reset_fog;
using dungeon::save_game;
using dungeon::save_text;
using dungeon::show_inventory;
using dungeon::spawn_items;
using dungeon::spawn_monsters;
using dungeon::try_move;
using dungeon::visit_cell;

}  // namespace dungeon
