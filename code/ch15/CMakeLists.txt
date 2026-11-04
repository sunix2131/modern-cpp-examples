# Ловушки (dangling_capture, bad_comparator, ex_find_bug) сюда не входят.
foreach(name algorithms_tour lambda_basics lambda_capture mutable_lambda eval_order_trap generic_lambda
             lambda_inside std_function ranges_projection remove_erase fold_left stable_sort
             ex_predict ex_find_bug_solution ex_filter_solution ex_rewrite_solution ex_group_solution)
    add_executable(ch15_${name} ${name}.cpp)
endforeach()
