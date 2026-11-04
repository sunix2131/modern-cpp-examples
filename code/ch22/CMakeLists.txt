# Ловушки (fold_direction_trap) и пример C++26 (pack_indexing) сюда не входят.
foreach(name variadic_count recursion_old fold_sum fold_print forward_trace no_forward_bug
             move_instead_forward make_like constrained_pack
             ex_predict ex_find_bug ex_find_bug_solution ex_largest_solution)
    add_executable(ch22_${name} ${name}.cpp)
endforeach()
