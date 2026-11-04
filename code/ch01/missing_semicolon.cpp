// Забытая точка с запятой — ошибка компиляции.
#include <print>

int main() {
    std::println("Раз")  // так нельзя: нет точки с запятой
    std::println("Два");
}

// build: expect-error
