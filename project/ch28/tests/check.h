// «Подземелье», глава 28: мини-фреймворк для тестов (тот же, что в code/ch28/mini_test).
// Макросы здесь оправданы: только они знают текст условия (#cond) и место в файле.
#pragma once

#include <functional>
#include <print>
#include <source_location>
#include <string_view>
#include <utility>
#include <vector>

namespace mini_test {

struct TestCase {
    std::string_view name;
    std::function<void()> body;
};

inline std::vector<TestCase>& registry() {          // все тесты программы
    static std::vector<TestCase> tests;
    return tests;
}

inline int& failures() {                            // провалы в текущем тесте
    static int count = 0;
    return count;
}

struct Registrar {                                  // регистрирует тест до начала main
    Registrar(std::string_view name, std::function<void()> body) {
        registry().push_back({name, std::move(body)});
    }
};

inline void report(std::string_view expr, std::source_location where) {
    ++failures();
    std::string_view file = where.file_name();
    file.remove_prefix(file.rfind('/') + 1);        // только имя файла, без пути (npos + 1 == 0)
    std::println("    ПРОВАЛ {}:{}: {}", file, where.line(), expr);
}

inline int run_all() {                              // вернет код для main: 0 — все прошло
    int failed_tests = 0;
    for (const TestCase& test : registry()) {
        failures() = 0;
        test.body();
        std::println("{} {}", failures() == 0 ? "[ ok ]" : "[FAIL]", test.name);
        failed_tests += failures() == 0 ? 0 : 1;
    }
    std::println("тестов: {}, провалено: {}", registry().size(), failed_tests);
    return failed_tests == 0 ? 0 : 1;
}

}  // namespace mini_test

// do { } while (false) — чтобы макрос вел себя как одна инструкция (упражнение 28.2).
// «...» вместо имени: запятая в CHECK(grid.at({2, 1}) == 'g') не разорвет условие.
#define CHECK(...)                                                           \
    do {                                                                     \
        if (!(__VA_ARGS__)) {                                                \
            mini_test::report(#__VA_ARGS__, std::source_location::current());\
        }                                                                    \
    } while (false)

#define MINI_TEST_CONCAT2(a, b) a##b
#define MINI_TEST_CONCAT(a, b) MINI_TEST_CONCAT2(a, b)

// TEST_CASE("имя") { … } — объявляет функцию-тест и регистрирует ее.
#define TEST_CASE(name) TEST_CASE_IMPL(name, MINI_TEST_CONCAT(mini_test_fn_, __LINE__))
#define TEST_CASE_IMPL(name, fn)                                             \
    static void fn();                                                        \
    static const mini_test::Registrar MINI_TEST_CONCAT(fn, _reg){name, fn};  \
    static void fn()
