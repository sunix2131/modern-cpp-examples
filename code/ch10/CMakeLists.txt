# Ловушки (pessimizing_move, ex_find_bug) сюда не входят.
foreach(name copy_cost move_trace std_move_is_cast moved_from noexcept_vector return_value
             const_move_trap use_after_move ex_predict ex_find_bug_solution ex_sink_solution)
    add_executable(ch10_${name} ${name}.cpp)
endforeach()
