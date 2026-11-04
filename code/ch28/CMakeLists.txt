# Ловушки и примеры с «плавающим» выводом (ex_find_bug, tidy_demo,
# chrono_bench) проверяет scripts/build_all.sh; failing_test и ex_predict
# нарочно завершаются с кодом 1 — поэтому их нет в ctest.
foreach(name failing_test ex_predict ex_find_bug_solution ex_price_tests_solution)
    add_executable(ch28_${name} ${name}.cpp)
endforeach()
add_executable(ch28_mini_test mini_test/main.cpp)

enable_testing()
add_test(NAME ch28_mini_test COMMAND ch28_mini_test)
add_test(NAME ch28_price_tests COMMAND ch28_ex_price_tests_solution)
