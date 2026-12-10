// C++26: std::inplace_vector — вектор с потолком, все элементы внутри объекта.
#include <inplace_vector>
#include <print>
#include <string>

int main() {
    std::inplace_vector<std::string, 3> belt;           // пояс на три зелья, без кучи
    belt.push_back("лечение");
    belt.push_back("сила");
    belt.push_back("скорость");
    std::println("на поясе {} из {}: {}", belt.size(), belt.capacity(), belt);

    if (!belt.try_push_back("невидимость")) {           // не влезло — пустой optional, без исключения
        std::println("четвертое не помещается");
    }
    try {
        belt.push_back("ловкость");                      // обычный push_back бросает
    } catch (const std::bad_alloc&) {
        std::println("push_back: bad_alloc");
    }
}

// build: std=c++26 flags=-Wno-deprecated-declarations
