// «Подземелье», глава 28: модульные тесты ядра игры.
// Каждый тест — маленький сценарий: «дано — сделали — проверили».
#include "check.h"

#include "autosave.h"
#include "game.h"
#include "grid.h"
#include "patrol.h"
#include "save.h"

#include <filesystem>
#include <fstream>
#include <string>

using namespace dungeon;

namespace {

Game new_game() {                           // свежая партия на первом уровне
    Level level{first_level};
    Game game{
        .level = level,
        .hero = Hero{hero_start, 10},
        .chest_loot = first_chest_loot(),
        .monsters = spawn_monsters(level),
        .floor_items = spawn_items(level),
    };
    reset_fog(game);
    return game;
}

std::filesystem::path temp_file(const std::string& name, const std::string& text) {
    auto path = std::filesystem::temp_directory_path() / name;
    std::ofstream{path} << text;
    return path;
}

}  // namespace

TEST_CASE("карта: стены, пол, сундук и выход") {
    Level level{first_level};
    CHECK(level.cell({0, 0}) == Cell::Wall);
    CHECK(level.cell(hero_start) == Cell::Floor);
    CHECK(level.cell({7, 1}) == Cell::Chest);
    CHECK(level.cell({7, 3}) == Cell::Exit);
    CHECK(level.cell({-5, 100}) == Cell::Wall);     // за краем — стена
}

TEST_CASE("команды разбираются по буквам") {
    CHECK(parse_command('w') == Command::Up);
    CHECK(parse_command('q') == Command::Quit);
    CHECK(parse_command('?') == Command::Unknown);
}

TEST_CASE("в стену не пройти, по полу — можно") {
    Game game = new_game();
    CHECK(!try_move(game, Command::Up));            // над стартом стена
    CHECK(game.hero.position() == hero_start);
    CHECK(try_move(game, Command::Down));
    CHECK(game.hero.position() == (Position{1, 2}));
}

TEST_CASE("крыса на пути — вместо шага бой") {
    Game game = new_game();
    CHECK(try_move(game, Command::Right));          // крыса делает шаг навстречу
    int rat_hp = game.monsters.front()->hp();
    CHECK(!try_move(game, Command::Right));         // уперлись в крысу: бой, а не шаг
    CHECK(game.monsters.front()->hp() < rat_hp);
}

TEST_CASE("сохранение и загрузка дают ту же партию") {
    Game game = new_game();
    try_move(game, Command::Down);
    auto path = temp_file("dungeon_test_roundtrip.save", save_text(game));
    auto loaded = load_game(game.level, path);
    CHECK(loaded.has_value());
    CHECK(loaded && save_text(*loaded) == save_text(game));
}

TEST_CASE("загрузка объясняет, что не так") {
    auto missing = load_game(Level{first_level}, "/нет/такого/файла.save");
    CHECK(!missing && missing.error().line == 0);

    auto path = temp_file("dungeon_test_broken.save", "hero 1 1 10 0\nmonster g три 3 5\n");
    auto broken = load_game(Level{first_level}, path);
    CHECK(!broken && broken.error().line == 2);     // номер строки с ошибкой
}

TEST_CASE("сетка: [x, y] и at смотрят в одну клетку") {
    Grid<char> grid{3, 2, '.'};
    grid[2, 1] = 'g';
    CHECK(grid.at({2, 1}) == 'g');
    const Grid<char>& view = grid;
    CHECK(view[0, 0] == '.');
}

TEST_CASE("маршрут туда-обратно") {
    Route route = back_and_forth({1, 0}, 2);
    int x = 0;
    int path[5]{};
    for (int& p : path) {
        x += route.next().dx;
        p = x;
    }
    CHECK(path[0] == 1 && path[1] == 2 && path[2] == 1 && path[3] == 0 && path[4] == 1);
    CHECK(Route{}.next().dx == 0);                  // пустой маршрут — стоим
}

TEST_CASE("автосохранение: в файле — последний снимок") {
    auto path = std::filesystem::temp_directory_path() / "dungeon_test.autosave";
    {
        AutoSaver saver{path};
        for (int i = 1; i <= 50; ++i) {
            saver.request("снимок " + std::to_string(i));
        }
    }                                               // деструктор: stop + join, хвост дописан
    std::ifstream in{path};
    std::string text;
    std::getline(in, text);
    CHECK(text == "снимок 50");
}

int main() {
    return mini_test::run_all();
}
