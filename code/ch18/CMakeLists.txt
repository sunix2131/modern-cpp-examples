# Ловушки (catch_by_value_trap, noexcept_terminate, optional_trap, assert_demo,
# nodiscard_trap, ex_find_bug) сюда не входят.
foreach(name error_codes exceptions_basic unwinding_raii strong_guarantee optional_basics
             variant_visit expected_basics expected_monadic
             ex_predict ex_find_bug_solution ex_buy_solution ex_rewrite_solution)
    add_executable(ch18_${name} ${name}.cpp)
endforeach()
