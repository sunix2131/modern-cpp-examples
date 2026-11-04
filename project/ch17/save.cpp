// «Подземелье», глава 17: формат сохранения — по строке на вещь, первое слово — что это.
//
//   hero 3 1 7 25          позиция, здоровье, золото
//   chest 1                открыт ли сундук
//   item 40 Меч +1         цена и имя предмета в сумке
//   monster g 3 3 2        символ, позиция, здоровье
//   floor 4 1 1 Хвост      позиция, цена и имя предмета на полу
#include "save.h"

#include <charconv>
#include <fstream>
#include <print>
#include <string>
#include <string_view>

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

bool save_game(const Game& game, const std::filesystem::path& path) {
    std::ofstream out{path};
    if (!out) {
        return false;
    }
    const Hero& hero = game.hero;
    std::println(out, "hero {} {} {} {}", hero.position().x, hero.position().y, hero.hp(), hero.gold());
    std::println(out, "chest {}", game.chest_open ? 1 : 0);
    for (const Item& item : hero.items()) {
        std::println(out, "item {} {}", item.price, item.name);
    }
    for (const auto& m : game.monsters) {
        std::println(out, "monster {} {} {} {}", m->symbol(), m->position().x, m->position().y, m->hp());
    }
    for (const auto& [pos, item] : game.floor_items) {
        std::println(out, "floor {} {} {} {}", pos.x, pos.y, item.price, item.name);
    }
    out.close();               // дописать буфер на диск: ошибка записи тоже попадёт в out
    return static_cast<bool>(out);
}

bool load_game(Game& game, const std::filesystem::path& path) {
    std::ifstream in{path};
    if (!in) {
        return false;
    }
    Game loaded{.level = game.level, .hero = Hero{Position{1, 1}, hero_max_hp}};
    std::string text;
    while (std::getline(in, text)) {
        std::string_view line = text;
        std::string_view kind = take_word(line);
        if (kind == "hero") {
            int x = 0, y = 0, hp = 0, gold = 0;
            if (!take_int(line, x) || !take_int(line, y) || !take_int(line, hp) || !take_int(line, gold)) {
                return false;
            }
            loaded.hero = Hero{Position{x, y}, hero_max_hp};
            loaded.hero.take_damage(hero_max_hp - hp);
            loaded.hero.add_gold(gold);
        } else if (kind == "chest") {
            int open = 0;
            if (!take_int(line, open)) {
                return false;
            }
            loaded.chest_open = open != 0;
        } else if (kind == "item") {
            int price = 0;
            if (!take_int(line, price)) {
                return false;
            }
            loaded.hero.add_item(Item{.price = price, .name = std::string{line}});   // остаток строки — имя
        } else if (kind == "monster") {
            std::string_view symbol = take_word(line);
            int x = 0, y = 0, hp = 0;
            if (symbol.size() != 1 || !take_int(line, x) || !take_int(line, y) || !take_int(line, hp)) {
                return false;
            }
            auto monster = make_monster(symbol[0], Position{x, y});
            if (!monster) {
                return false;
            }
            monster->take_hit(monster->hp() - hp);                   // восстановить раны
            loaded.monsters.push_back(std::move(monster));
        } else if (kind == "floor") {
            int x = 0, y = 0, price = 0;
            if (!take_int(line, x) || !take_int(line, y) || !take_int(line, price)) {
                return false;
            }
            loaded.floor_items.insert_or_assign(Position{x, y}, Item{.price = price, .name = std::string{line}});
        } else {
            return false;                                            // незнакомая строка
        }
    }
    if (!loaded.chest_open) {
        loaded.chest_loot = first_chest_loot();
    }
    game = std::move(loaded);                                        // всё прочитано — заменяем разом
    return true;
}

}  // namespace dungeon
