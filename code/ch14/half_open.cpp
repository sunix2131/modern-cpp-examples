// Полуоткрытый диапазон [begin, end): end — «за последним».
#include <print>
#include <vector>

void show(std::vector<int>::const_iterator first, std::vector<int>::const_iterator last) {
    std::print("[");
    for (auto it = first; it != last; ++it) {
        std::print(" {}", *it);
    }
    std::println(" ] — элементов: {}", last - first);
}

int main() {
    const std::vector<int> hp{10, 7, 3, 9, 4};
    show(hp.begin(), hp.end());                 // весь вектор
    show(hp.begin() + 1, hp.begin() + 3);       // элементы 1 и 2, но не 3
    show(hp.begin() + 2, hp.begin() + 2);       // пустой диапазон: first == last

    std::vector<int> empty;
    std::println("пустой: begin == end? {}", empty.begin() == empty.end());
}
