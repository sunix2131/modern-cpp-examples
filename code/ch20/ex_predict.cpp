// Упражнение «Предскажи вывод». Сначала подумай, потом запускай!
#include <concepts>
#include <print>
#include <string>
#include <vector>

template <typename T>
concept HasSize = requires(const T& t) { t.size(); };

void info(const auto&) { std::print("A "); }
void info(const HasSize auto&) { std::print("B "); }
void info(const std::integral auto&) { std::print("C "); }

int main() {
    info(5);
    info('x');
    info(5.0);
    info(std::string{"меч"});
    info(std::vector<int>{});
    info("литерал");
    std::println();
    std::println("{} {} {}", std::integral<bool>, std::floating_point<int>, HasSize<int[3]>);
}
