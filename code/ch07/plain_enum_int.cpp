// Старый enum молча превращается в int и сравнивается с чем угодно.
#include <print>

enum Cell { Wall, Floor };
enum Door { Open, Closed };

int main() {
    Cell c = Floor;
    Door d = Closed;
    int n = c + 10;                       // арифметика над клеткой — бессмыслица
    bool same = (static_cast<int>(c) == static_cast<int>(d));  // а без cast-ов — предупреждение
    std::println("{} {}", n, same);
}
