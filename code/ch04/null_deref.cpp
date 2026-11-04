// Разыменование пустого указателя.
#include <print>

int read_hp(int* hp) {
    return *hp;               // так нельзя: hp может быть nullptr
}

int main() {
    int* nobody = nullptr;
    std::println("{}", read_hp(nobody));
}

// build: expect-sanitizer=address:SEGV
