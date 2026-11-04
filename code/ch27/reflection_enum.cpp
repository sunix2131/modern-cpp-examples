// C++26: статическая рефлексия — enum в строку без ручного switch.
#include <meta>
#include <print>
#include <string_view>

enum class Cell { Wall, Floor, Chest, Exit };

template <typename E>
constexpr std::string_view to_string(E value) {
    // ^^E — «отражение» типа E: компилятор показывает свой код как данные.
    template for (constexpr auto e : std::define_static_array(std::meta::enumerators_of(^^E))) {
        if (value == [:e:]) {               // [:e:] — обратно из отражения в значение
            return std::meta::identifier_of(e);
        }
    }
    return "<?>";
}

int main() {
    std::println("{} {} {}", to_string(Cell::Chest), to_string(Cell::Wall), to_string(Cell::Exit));
    constexpr std::size_t count = std::meta::enumerators_of(^^Cell).size();   // считает компилятор
    std::println("в Cell {} значения", count);
}

// build: gcc-only std=c++26 flags=-freflection
