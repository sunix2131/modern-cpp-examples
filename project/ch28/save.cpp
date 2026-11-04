// «Подземелье», глава 28: формат сохранения — по строке на вещь, первое слово — что это.
//
//   hero 3 1 7 25          позиция, здоровье, золото
//   chest 1                открыт ли сундук
//   item 40 Меч +1         цена и имя предмета в сумке
//   monster g 3 3 2        символ, позиция, здоровье
//   floor 4 1 1 Хвост      позиция, цена и имя предмета на полу
#include "save.h"

#include <charconv>
#include <fstream>
#include <format>
#include <iterator>
#include <string>
#include <string_view>
#include <utility>

namespace dungeon {

namespace {

constexpr int hero_max_hp = 10;

// Отрезать первое слово от строки: вернуть его, а строку сдвинуть дальше.
std::string_view take_word(std::string_view& line) {
    auto space = line.find(' ');
    std::string_view word = line.substr(0, space);
    line.remove_prefix(space == std::string_view::npos ? line.size() : space + 1);
    return word;
}

// Прочитать число-слово; false, если это не число.
bool take_int(std::string_view& line, int& out) {
    std::string_view word = take_word(line);
    auto [rest, error] = std::from_chars(word.data(), word.data() + word.size(), out);
    return error == std::errc{} && rest == word.data() + word.size();
}

}  // namespace

std::string save_text(const Game& game) {
    std::string text;
    auto out = std::back_inserter(text);
    const Hero& hero = game.hero;
    std::format_to(out, "hero {} {} {} {}\n", hero.position().x, hero.position().y, hero.hp(), hero.gold());
    std::format_to(out, "chest {}\n", game.chest_open ? 1 : 0);
    for (const Item& item : hero.items()) {
        std::format_to(out, "item {} {}\n", item.price, item.name);
    }
    for (const auto& m : game.monsters) {
        std::format_to(out, "monster {} {} {} {}\n", m->symbol(), m->position().x, m->position().y, m->hp());
    }
    for (const auto& [pos, item] : game.floor_items) {
        std::format_to(out, "floor {} {} {} {}\n", pos.x, pos.y, item.price, item.name);
    }
    return text;
}

bool save_game(const Game& game, const std::filesystem::path& path) {
    std::ofstream out{path};
    out << save_text(game);
    out.close();               // дописать буфер на диск: ошибка записи тоже попадёт в out
    return static_cast<bool>(out);
}

std::expected<Game, LoadError> load_game(const Level& level, const std::filesystem::path& path) {
    std::ifstream in{path};
    if (!in) {
        return std::unexpected{LoadError{0, "не удалось открыть файл"}};
    }
    Game loaded{.level = level, .hero = Hero{Position{1, 1}, hero_max_hp}};
    std::string text;
    int number = 0;
    auto fail = [&number](std::string reason) {             // ошибка с номером текущей строки
        return std::unexpected{LoadError{number, std::move(reason)}};
    };
    while (std::getline(in, text)) {
        number = number + 1;
        std::string_view line = text;
        std::string_view kind = take_word(line);
        if (kind == "hero") {
            int x = 0, y = 0, hp = 0, gold = 0;
            if (!take_int(line, x) || !take_int(line, y) || !take_int(line, hp) || !take_int(line, gold)) {
                return fail("герой: ожидались 4 числа");
            }
            if (hp < 1 || hp > hero_max_hp) {
                return fail("герой: здоровье вне 1.." + std::to_string(hero_max_hp));
            }
            loaded.hero = Hero{Position{x, y}, hero_max_hp};
            loaded.hero.take_damage(hero_max_hp - hp);
            loaded.hero.add_gold(gold);
        } else if (kind == "chest") {
            int open = 0;
            if (!take_int(line, open)) {
                return fail("сундук: ожидалось 0 или 1");
            }
            loaded.chest_open = open != 0;
        } else if (kind == "item") {
            int price = 0;
            if (!take_int(line, price) || line.empty()) {
                return fail("предмет: ожидались цена и имя");
            }
            loaded.hero.add_item(Item{.price = price, .name = std::string{line}});
        } else if (kind == "monster") {
            std::string_view symbol = take_word(line);
            int x = 0, y = 0, hp = 0;
            if (symbol.size() != 1 || !take_int(line, x) || !take_int(line, y) || !take_int(line, hp)) {
                return fail("монстр: ожидались символ и три числа");
            }
            auto monster = make_monster(symbol[0], Position{x, y});
            if (!monster) {
                return fail("неизвестный монстр «" + std::string{symbol} + "»");
            }
            monster->take_hit(monster->hp() - hp);
            loaded.monsters.push_back(std::move(monster));
        } else if (kind == "floor") {
            int x = 0, y = 0, price = 0;
            if (!take_int(line, x) || !take_int(line, y) || !take_int(line, price) || line.empty()) {
                return fail("предмет на полу: ожидались позиция, цена и имя");
            }
            loaded.floor_items.insert_or_assign(Position{x, y}, Item{.price = price, .name = std::string{line}});
        } else {
            return fail("непонятная строка «" + std::string{kind} + "»");
        }
    }
    if (!loaded.chest_open) {
        loaded.chest_loot = first_chest_loot();
    }
    return loaded;                                          // Game перемещается в expected
}

}  // namespace dungeon
