// next, prev, distance и back_inserter — помощники для любых итераторов.
#include <algorithm>
#include <iterator>
#include <list>
#include <print>
#include <string>
#include <vector>

int main() {
    std::list<std::string> route{"зал", "кухня", "склеп", "башня"};   // у list нет it + 2

    auto third = std::next(route.begin(), 2);          // два шага вперед
    auto last = std::prev(route.end());                // шаг назад от end
    std::println("третья: {}, последняя: {}", *third, *last);
    std::println("от начала до склепа шагов: {}", std::distance(route.begin(), third));

    std::vector<std::string> visited;
    std::copy(route.begin(), third, std::back_inserter(visited));   // копировать с push_back
    std::println("посетили {}: {} и {}", visited.size(), visited[0], visited[1]);
}
