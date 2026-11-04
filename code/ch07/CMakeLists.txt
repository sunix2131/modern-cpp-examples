# Ловушки (private_access, reorder_trap, explicit_ok, plain_enum_trap,
# ex_const_method) сюда не входят.
foreach(name position_struct designated_init methods broken_invariant health_class
             explicit_trap enum_class plain_enum_int structured_bindings padding ctor_kinds
             ex_predict ex_wallet_solution ex_layout ex_mutable_solution ex_potions_solution)
    add_executable(ch07_${name} ${name}.cpp)
endforeach()
