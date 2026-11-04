# Ловушки (const_iter_error, invalidation_bug, ex_find_bug) сюда не входят.
foreach(name iter_basics half_open range_for_expanded reverse erase_in_loop_bug erase_loop erase_if
             map_iter iterator_categories iter_helpers custom_range
             ex_predict ex_find_bug_solution ex_find_first_solution)
    add_executable(ch14_${name} ${name}.cpp)
endforeach()
