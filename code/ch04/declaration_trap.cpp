// Звездочка относится к имени, а не к типу.
#include <type_traits>

int main() {
    int* a, b;   // так нельзя (читается обманчиво): a — указатель, b — просто int
    static_assert(std::is_same_v<decltype(a), int*>);
    static_assert(std::is_same_v<decltype(b), int>);
    a = nullptr;
    b = 0;
    return b;
}
