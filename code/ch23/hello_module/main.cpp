import std;                            // вся стандартная библиотека одной строкой

int main() {
    std::vector<std::string> party{"Арья", "Борис", "Карл"};
    std::ranges::sort(party, std::greater{});
    std::println("В отряде: {}", party);
}
