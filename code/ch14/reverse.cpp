// Обратные итераторы: идем с конца, но ++ по-прежнему «вперед».
#include <print>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> log{"вошел", "нашел сундук", "побил крысу", "вышел"};
    std::print("с конца:");
    for (auto it = log.rbegin(); it != log.rend(); ++it) {
        std::print(" [{}]", *it);
    }
    std::println();
    std::println("последнее событие: {}", *log.rbegin());
}
