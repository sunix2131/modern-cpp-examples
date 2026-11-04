// *opt у пустого optional — UB; в libstdc++ без -O срабатывает проверка.
#include <optional>
#include <print>

int main() {
    std::optional<int> gold;
    try {
        std::println("{}", gold.value());        // value() честно бросает
    } catch (const std::bad_optional_access& e) {
        std::println("value(): {}", e.what());
    }
    std::println("{}", *gold);                   // так нельзя: * не проверяет
}

// build: expect-abort
