// Размер и емкость: как растет vector.
#include <print>
#include <vector>

int main() {
    std::vector<int> v;
    std::size_t last_capacity = v.capacity();
    std::println("размер {:>3}, емкость {:>3}", v.size(), v.capacity());
    for (int i = 0; i < 100; ++i) {
        v.push_back(i);
        if (v.capacity() != last_capacity) {          // печатаем только моменты переезда
            std::println("размер {:>3}, емкость {:>3}, буфер {}", v.size(), v.capacity(),
                         static_cast<const void*>(v.data()));
            last_capacity = v.capacity();
        }
    }
}

// build: output-varies
