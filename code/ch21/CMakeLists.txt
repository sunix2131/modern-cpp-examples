# Ловушки (consteval_error, consteval_range_error, if_constexpr_trap, constexpr_ub,
# level_check_error, ex_find_bug) сюда не входят.
foreach(name constexpr_func consteval_only if_constexpr constexpr_vector if_consteval level_check
             ex_predict ex_find_bug_solution ex_table_solution)
    add_executable(ch21_${name} ${name}.cpp)
endforeach()
