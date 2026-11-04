// Сквозной проект «Подземелье», состояние после главы 27:
// сетка — окно std::mdspan и grid[x, y], предметы на полу — std::flat_map.
import std;
import dungeon;

int main() {
    dungeon::GameLog log{"dungeon.log"};
    const std::filesystem::path save_path = "dungeon.save";
    dungeon::AutoSaver autosave{"dungeon.autosave"};   // фоновый поток стартует здесь
    dungeon::Level level{dungeon::first_level};
    dungeon::Game game{
        .level = level,
        .hero = dungeon::Hero{dungeon::hero_start, 10},
        .chest_loot = dungeon::first_chest_loot(),
        .monsters = dungeon::spawn_monsters(level),
        .floor_items = dungeon::spawn_items(level),
    };
    dungeon::reset_fog(game);

    while (true) {
        dungeon::draw(game);
        std::print("Ход (w/a/s/d, i — сумка, x — хлам, v — сохранить, l — загрузить, q — выход): ");
        char input = 'q';
        if (!(std::cin >> input)) {
            input = 'q';
        }
        std::println("{}", input);

        dungeon::Command command = dungeon::parse_command(input);
        if (command == dungeon::Command::Quit) {
            log.write("игрок вышел, автосохранений записано: {}", autosave.saved());
            std::println("До встречи!");
            return 0;                       // log всё равно запишет итог: сработает деструктор
        }
        if (command == dungeon::Command::Inventory) {
            dungeon::show_inventory(game);
            continue;
        }
        if (command == dungeon::Command::Save) {
            bool ok = dungeon::save_game(game, save_path);
            std::println("{} {}.", ok ? "Игра сохранена в" : "Не удалось сохранить в", save_path.string());
            log.write("сохранение: {}", ok ? "да" : "нет");
            continue;
        }
        if (command == dungeon::Command::Load) {
            if (auto loaded = dungeon::load_game(game.level, save_path)) {
                game = std::move(*loaded);
                dungeon::reset_fog(game);          // туман в сохранение не входит — открываем заново
                std::println("Загружено из {}.", save_path.string());
                log.write("загрузка: да");
            } else {
                const dungeon::LoadError& e = loaded.error();
                std::println("Не удалось загрузить {} (строка {}): {}.", save_path.string(), e.line, e.reason);
                log.write("загрузка: ошибка в строке {}: {}", e.line, e.reason);
            }
            continue;
        }
        if (command == dungeon::Command::Drop) {
            int dropped = dungeon::drop_junk(game);
            log.write("выброшено предметов: {}", dropped);
            continue;
        }
        if (command == dungeon::Command::Unknown) {
            std::println("Не понимаю '{}'", input);
            continue;
        }
        if (dungeon::try_move(game, command)) {
            autosave.request(dungeon::save_text(game));   // снимок — здесь, запись — в фоне
            log.write("ход '{}' -> {}, HP {}", input, game.hero.position(), game.hero.hp());
            if (dungeon::visit_cell(game)) {
                log.write("конец игры, золото {}", game.hero.gold());
                return 0;
            }
        }
        if (!game.hero.alive()) {
            std::println("Герой пал.");
            log.write("герой пал в бою");
            return 0;
        }
    }
}
