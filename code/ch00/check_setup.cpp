// «Осмотр мастерской»: кто нас компилирует и какой стандарт включён.
#include <print>
#include <version>  // макросы проверки возможностей библиотеки

int main() {
#if defined(__clang__)
    std::println("Компилятор: Clang {}.{}", __clang_major__, __clang_minor__);
#elif defined(__GNUC__)
    std::println("Компилятор: GCC {}.{}", __GNUC__, __GNUC_MINOR__);
#elif defined(_MSC_VER)
    std::println("Компилятор: MSVC {}", _MSC_VER);
#else
    std::println("Компилятор: какой-то другой");
#endif

    std::println("Стандарт (__cplusplus): {}", __cplusplus);

    // Если <print> нет совсем, программа не соберётся ещё на строке #include.
#if defined(__cpp_lib_print)
    std::println("std::print: есть");
#endif
#if defined(__cpp_lib_expected)
    std::println("std::expected: есть");
#else
    std::println("std::expected: нет (понадобится в главе 18)");
#endif
}

// build: output-varies
