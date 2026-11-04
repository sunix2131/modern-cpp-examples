# Ловушки (unique_copy_error, cycle_leak, double_owner_trap, dangling_get,
# ex_find_bug) сюда не входят.
foreach(name unique_basic unique_transfer unique_in_vector shared_count weak_fix pass_by_ref
             ex_predict ex_find_bug_solution ex_stable_solution)
    add_executable(ch11_${name} ${name}.cpp)
endforeach()
