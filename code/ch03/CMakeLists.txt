# Примеры без предупреждений. Ловушки (fallthrough_trap, unsigned_loop,
# missing_return, overload_ambiguous, stack_overflow, ex_overload_pick) не входят.
foreach(name if_else short_circuit if_init switch_commands loops read_numbers
             functions overload scope call_stack recursion
             ex_predict ex_off_by_one ex_clamp_solution)
    add_executable(ch03_${name} ${name}.cpp)
endforeach()
add_executable(ch03_ex_game_answer ex_game_answer/main.cpp)
