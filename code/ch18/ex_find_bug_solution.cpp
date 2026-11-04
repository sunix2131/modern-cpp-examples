// От частного к общему.
#include <print>
#include <stdexcept>
#include <string>

void open_chest(const std::string& key) {
    if (key != "золотой") {
        throw std::invalid_argument{"не тот ключ: " + key};
    }
}

int main() {
    try {
        open_chest("ржавый");
    } catch (const std::invalid_argument& e) {      // сначала самый точный тип
        std::println("попробуй другой ключ ({})", e.what());
    } catch (const std::exception& e) {             // потом общий
        std::println("что-то пошло не так: {}", e.what());
    }
}
