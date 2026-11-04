// Свой класс в range-for: достаточно begin() и end().
#include <print>
#include <string>
#include <vector>

class Quiver {
public:
    void add(const std::string& arrow) { arrows_.push_back(arrow); }

    auto begin() const { return arrows_.begin(); }   // отдаём итераторы вектора —
    auto end() const { return arrows_.end(); }       // и сами становимся «диапазоном»

private:
    std::vector<std::string> arrows_;                // но сам вектор наружу не показываем
};

int main() {
    Quiver quiver;
    quiver.add("обычная");
    quiver.add("огненная");
    quiver.add("ледяная");
    for (const std::string& arrow : quiver) {
        std::print("[{}] ", arrow);
    }
    std::println();
}
