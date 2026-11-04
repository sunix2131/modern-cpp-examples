// Объект после перемещения жив: его можно уничтожить или наполнить заново.
#include <print>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::vector<std::string> chest{"меч", "щит", "зелье"};
    std::vector<std::string> backpack = std::move(chest);

    std::println("в рюкзаке {}", backpack.size());
    chest.clear();                       // приводим в известное состояние…
    chest.push_back("камень");           // …и пользуемся снова
    std::println("в сундуке снова {}: {}", chest.size(), chest[0]);
}
