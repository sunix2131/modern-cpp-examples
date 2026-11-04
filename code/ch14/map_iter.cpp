// Итераторы map устойчивы: вставка не портит закладки на другие элементы.
#include <map>
#include <print>
#include <string>

int main() {
    std::map<std::string, int> kills{{"гоблин", 3}, {"крыса", 5}};
    auto rat = kills.find("крыса");                 // закладка на крысу
    for (int i = 0; i < 100; ++i) {
        kills.try_emplace("монстр" + std::to_string(i), i);   // много вставок
    }
    std::println("{} = {}", rat->first, rat->second);   // закладка цела: узлы не переезжают

    kills.erase(kills.find("гоблин"));              // удаление — портит только удалённый
    std::println("{} = {}, видов {}", rat->first, rat->second, kills.size());
}
