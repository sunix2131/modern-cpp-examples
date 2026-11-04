# Ловушки (manual_cleanup, copy_raii_bug, copy_deleted, throwing_destructor,
# ex_find_bug) сюда не входят.
foreach(name destructor_basics destructor_order scoped_timer file_raii raii_exception
             ex_predict ex_find_bug_solution ex_counter_solution ex_members ex_modern_solution)
    add_executable(ch08_${name} ${name}.cpp)
endforeach()
