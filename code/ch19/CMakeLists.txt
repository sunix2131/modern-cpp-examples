# Ловушки (deduction_fail, template_error, vector_bool_trap, template_link/,
# ex_find_bug) сюда не входят.
foreach(name max_template grid_template ctad nontype_param instantiation specialization
             ex_predict ex_find_bug_solution ex_stack_solution)
    add_executable(ch19_${name} ${name}.cpp)
endforeach()
