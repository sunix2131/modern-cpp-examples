// Направление свёртки важно — правая начинает с конца.
#include <string>

template <typename... Ts>
auto glue(const Ts&... parts) {
    return (parts + ...);                    // правая: "нный " + "шар" — два литерала
}

int main() {
    std::string spell = glue(std::string{"огне"}, "нный ", "шар");
    return static_cast<int>(spell.size());
}

// build: expect-error
