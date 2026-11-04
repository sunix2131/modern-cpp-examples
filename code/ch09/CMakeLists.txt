# Ловушки (shallow_copy_bug, self_assign_bug, const_eq_trap, ex_find_bug)
# сюда не входят.
foreach(name value_semantics copy_trace deep_copy rule_of_zero position_ops
             spaceship_default spaceship partial_ordering
             ex_predict ex_find_bug_solution ex_money_solution ex_rewrite_solution)
    add_executable(ch09_${name} ${name}.cpp)
endforeach()
