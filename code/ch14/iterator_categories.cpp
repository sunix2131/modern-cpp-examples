// Категории итераторов — концепты C++20 проверяют их при компиляции.
#include <forward_list>
#include <iterator>
#include <list>
#include <map>
#include <print>
#include <vector>

int main() {
    using VecIt = std::vector<int>::iterator;
    using ListIt = std::list<int>::iterator;
    using FwdIt = std::forward_list<int>::iterator;
    using MapIt = std::map<int, int>::iterator;

    static_assert(std::contiguous_iterator<VecIt>);          // проверка при компиляции
    static_assert(std::bidirectional_iterator<ListIt>);
    static_assert(!std::random_access_iterator<ListIt>);

    std::println("vector:       произвольный доступ? {}", std::random_access_iterator<VecIt>);
    std::println("list:         произвольный доступ? {}, назад? {}",
                 std::random_access_iterator<ListIt>, std::bidirectional_iterator<ListIt>);
    std::println("forward_list: назад? {}", std::bidirectional_iterator<FwdIt>);
    std::println("map:          произвольный доступ? {}, назад? {}",
                 std::random_access_iterator<MapIt>, std::bidirectional_iterator<MapIt>);
}
