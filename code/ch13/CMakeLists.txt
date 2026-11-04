# Ловушки (index_trap, ref_invalidation, ex_find_bug) сюда не входят.
foreach(name vector_growth reserve at_vs_index array_basics string_basics string_utf8_size sso
             map_basics map_bracket_trap unordered_map_basics set_basics
             ex_predict ex_find_bug_solution ex_inventory_solution)
    add_executable(ch13_${name} ${name}.cpp)
endforeach()
