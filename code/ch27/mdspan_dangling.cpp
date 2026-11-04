// Ловушка: mdspan не владеет данными. Вектор вырос — старая память освобождена.
#include <mdspan>
#include <print>
#include <vector>

int main() {
    std::vector<int> gold(4, 10);
    std::mdspan chests{gold.data(), 2, 2};  // окно на текущий буфер вектора
    gold.push_back(99);                     // буфер переехал, окно смотрит на старый
    std::println("{}", chests[1, 1]);       // чтение освобождённой памяти
}

// build: expect-sanitizer=address:heap-use-after-free
