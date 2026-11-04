// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <map>
#include <print>
#include <set>
#include <string>
#include <vector>

int main() {
    std::vector<int> v;
    v.reserve(10);
    v.push_back(1);
    v.push_back(2);
    v.resize(5);
    std::println("{} {} {}", v.size(), v.capacity() >= 10, v[4]);
    v.clear();
    std::println("{} {}", v.size(), v.capacity() >= 10);

    std::map<int, std::string> floors{{3, "склеп"}, {1, "зал"}, {2, "кухня"}};
    floors[0] = "подвал";
    for (const auto& [n, room] : floors) {
        std::print("{}:{} ", n, room);
    }
    std::println();

    std::set<char> letters;
    for (char c : std::string{"абракадабра"}) {   // осторожно: кириллица в UTF-8!
        letters.insert(c);
    }
    std::println("{}", letters.size());
}
