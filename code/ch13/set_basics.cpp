// std::set — множество: каждый элемент один раз, по порядку.
#include <print>
#include <set>
#include <string>

int main() {
    std::set<std::string> visited;
    for (const char* room : {"зал", "кухня", "зал", "склеп", "кухня"}) {
        auto [it, inserted] = visited.insert(room);
        std::println("{:<6} {}", *it, inserted ? "новая комната" : "уже были");
    }
    std::print("посещено {}:", visited.size());
    for (const auto& room : visited) {
        std::print(" {}", room);
    }
    std::println();
}
